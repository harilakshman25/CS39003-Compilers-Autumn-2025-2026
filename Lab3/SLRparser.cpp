#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <variant> 
#include "tokens.h"

using namespace std;

extern int yylex();
extern "C" char* yytext;
extern "C" FILE* yyin;

int cur_token;

map<string, string> symbol_table;

using Val = variant<int, string>;

struct FAstack {    //Finite Automaton Stack
    int state;
    Val val;
};

vector<FAstack> parse_stack;

map<int, map<int, string>> action_table;
map<int, map<char, int>> goto_table;
map<int, pair<char, int>> rule_info;    // for the head and the count of symbols on the right for each production

string repeat_string(string s, int n) {
    if (n <= 0) return "";
    string result = "";
    for (int i = 0; i < n; ++i) {
        result += s;
    }
    return result;
}

string sym_lookup(const std::string& name) {
    if (symbol_table.count(name)) return symbol_table[name];
    return "";
}

void initialize_tables() {
    rule_info = {
        {1, {'L', 3}}, {2, {'E', 2}}, {3, {'R', 0}}, {4, {'R', 2}}, {5, {'A', 2}}, 
        {6, {'X', 0}}, {7, {'X', 2}}, {8, {'B', 1}}, {9, {'B', 1}}, {10, {'B', 3}}
    };

    goto_table = {
        {0, {{'L', 1}}}, {5, {{'E', 4}, {'A', 6}, {'B', 15}}},
        {6, {{'R', 3}}}, {7, {{'E', 13}, {'A', 6}, {'B', 15}}},
        {10,{{'E', 8}, {'A', 6}, {'B', 15}}}, {15, {{'X', 14}}}
    };

    action_table = {
        {0, {{ID, "s2"}}}, {1, {{EOL, "ACC"}}}, {2, {{ASG, "s5"}}},
        {3, {{RPN, "r2"}, {EOL, "r2"}}}, {4, {{EOL, "r1"}}},
        {5, {{STR, "s11"}, {REF, "s12"}, {LPN, "s10"}}},
        {6, {{PLUS, "s7"}, {RPN, "r3"}, {EOL, "r3"}}},
        {7, {{STR, "s11"}, {REF, "s12"}, {LPN, "s10"}}},
        {8, {{RPN, "s9"}}},
        {9, {{PLUS, "r10"}, {CRT, "r10"}, {RPN, "r10"}, {EOL, "r10"}}},
        {10,{{STR, "s11"}, {REF, "s12"}, {LPN, "s10"}}},
        {11,{{PLUS, "r8"}, {CRT, "r8"}, {RPN, "r8"}, {EOL, "r8"}}},
        {12,{{PLUS, "r9"}, {CRT, "r9"}, {RPN, "r9"}, {EOL, "r9"}}},
        {13,{{RPN, "r4"}, {EOL, "r4"}}}, {14,{{PLUS, "r5"}, {RPN, "r5"}, {EOL, "r5"}}},
        {15,{{PLUS, "r6"}, {CRT, "s16"}, {RPN, "r6"}, {EOL, "r6"}}},
        {16,{{NUM, "s17"}}}, {17,{{PLUS, "r7"}, {RPN, "r7"}, {EOL, "r7"}}}
    };
}

void parse_line() {
    parse_stack.clear();
    parse_stack.push_back({0, 0});   // default Val = int(0)
    bool continuous_line = true;

    while (true) {
        int top_state = parse_stack.back().state;
        
        string action_str = action_table[top_state][cur_token];
        if (action_str.empty()) {
            cerr << "\nParse Error: Unexpected token '" << yytext << "' in state " << top_state << endl;
            exit(1);
        }
        
        if (continuous_line) cout << top_state;
        else cout << " ";

        if (action_str == "ACC") return;

        char action_type = action_str[0];
        int action_num = stoi(action_str.substr(1));

        if (action_type == 's') {
            cout << " [s" << action_num << "] -> ";
            
            FAstack new_element = {action_num, 0};
            if (cur_token == ID || cur_token == STR) new_element.val = string(yytext);
            else if (cur_token == REF) new_element.val = string(yytext + 1);
            else if (cur_token == NUM) new_element.val = atoi(yytext);
            
            parse_stack.push_back(new_element);
            cur_token = yylex();
            continuous_line = true;

        } else if (action_type == 'r') {
            auto rule = rule_info[action_num];
            char head = rule.first;
            int pop_count = rule.second;

            cout << " [r" << action_num << "]";

            vector<FAstack> popped;
            for (int i = 0; i < pop_count; ++i) {
                popped.push_back(parse_stack.back());
                parse_stack.pop_back();
                cout << " <- " << parse_stack.back().state;
            }
            reverse(popped.begin(), popped.end());
            
            int prev_state = parse_stack.back().state;
            int next_state = goto_table.at(prev_state).at(head);
            
            Val new_val;
            switch (action_num) {
                case 1: {  // L -> ID = E
                    string var = get<string>(popped[0].val);
                    string val = get<string>(popped[2].val);
                    symbol_table[var] = val;
                    cout << " -> " << next_state << "\n  -> ACCEPT\n+++ Stored " << var << " = " << val << endl << endl;
                    cur_token = yylex();
                    return;
                }
                case 2: new_val = get<string>(popped[0].val) + get<string>(popped[1].val); break;  // E -> A R
                case 3: new_val = string(""); break;  // R -> ε
                case 4: new_val = get<string>(popped[1].val); break;  // R -> + E
                case 5: new_val = repeat_string(get<string>(popped[0].val), get<int>(popped[1].val)); break; // A -> B X 
                case 6: new_val = 1; break;   // X -> ε
                case 7: new_val = get<int>(popped[1].val); break;   // X -> ^ NUM
                case 8: new_val = get<string>(popped[0].val); break;   // B -> STR
                case 9: new_val = sym_lookup(get<string>(popped[0].val)); break;  // B -> $ID
                case 10: new_val = get<string>(popped[1].val); break;  // B -> (E)
            }

            parse_stack.push_back({next_state, new_val});
            cout << " -> " << next_state << endl;
            continuous_line = false;
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) { 
        cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1; 
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        cerr << "Error: Could not open file '" << argv[1] << "' for reading.\n";
        return 1;
    }

    initialize_tables();
    cur_token = yylex();
    
    while (cur_token != 0) {
        if (cur_token == EOL) {
            cur_token = yylex(); 
            continue; 
        }
        cout << "+++ Going to parse next statement" << endl;
        parse_line();
    }
    
    fclose(yyin);
    return 0;
}
