#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include "tokens.h" 

using namespace std;

extern int yylex();         
extern "C" char* yytext;    

int current_token;

unordered_map<string, string> symbol_table;

string EXPR();
string ARG();
string BASE();
string XPNT();
string REST();
void LINE();


// XPNT -> ^ NUM | ε (epsilon)
string XPNT() {
    // If we see a caret, we have an exponent
    if (current_token == CRT) {
        current_token = yylex(); // Consume '^'
        if (current_token == NUM) {
            string exponent_str = yytext;
            current_token = yylex(); // Consume the number
            return exponent_str; 
        } else {
            cout << "Parse Error: Expected number after '^'" << endl;
            exit(1);
        }
    }
    // Epsilon case: No exponent, so the power is 1
    return "1";
}

// BASE -> STR | REF | ( EXPR )
string BASE() {
    string result;
    if (current_token == STR) {
        result = yytext;
        current_token = yylex(); // Consume STR
    } else if (current_token == REF) {
        // yytext includes the '$', so we skip the first character
        string var_name = string(yytext + 1);
        if (symbol_table.count(var_name)) {
            result = symbol_table[var_name];
        } else {
            cout << "Warning: Undefined variable '$" << var_name << "'" << endl;
            result = ""; 
        }
        current_token = yylex(); // Consume REF
    } else if (current_token == LPN) {
        current_token = yylex(); // Consume '('
        result = EXPR();
        if (current_token != RPN) {
            cout << "Parse Error: Expected ')'" << endl;
            exit(1);
        }
        current_token = yylex(); // Consume ')'
    } else {
        cout << "Parse Error: Invalid expression component." << endl;
        exit(1);
    }
    return result;
}

// ARG -> BASE XPNT
string ARG() {
    string base_str = BASE();
    string exponent_str = XPNT();

    int exponent = stoi(exponent_str);
    string result = "";
    for (int i = 0; i < exponent; ++i) {
        result += base_str;
    }
    return result;
}

// REST -> . EXPR | ε (epsilon)
string REST() {
    // If we see a dot, there is more to concatenate
    if (current_token == DOT) {
        current_token = yylex(); // Consume '.'
        return EXPR(); // The rest of the expression
    }
    // Epsilon case: No more concatenation
    return "";
}

// EXPR -> ARG REST
string EXPR() {
    string arg_val = ARG();
    string rest_val = REST();
    return arg_val + rest_val;
}

// LINE -> ID = EXPR EOL
void LINE() {
    if (current_token != ID) {
        cout << "Parse Error: Expected variable name at start of line." << endl;
        exit(1);
    }
    string var_name = yytext;
    current_token = yylex(); // Consume ID

    if (current_token != ASG) {
        cout << "Parse Error: Expected '=' after variable name." << endl;
        exit(1);
    }
    current_token = yylex(); // Consume '='

    string value = EXPR();

    if (current_token != EOL) {
        cout << "Parse Error: Expected end of line." << endl;
        exit(1);
    }

    symbol_table[var_name] = value;
    cout << "+++ Storing " << var_name << " = " << value << endl;
}

int main() {
    current_token = yylex();

    while (current_token != 0) {
        if (current_token == EOL) {
            current_token = yylex();
            continue;
        }
        LINE();
        current_token = yylex();
    }

    return 0;
}
