%{
#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <cstdio>
#include <algorithm>

using namespace std;

map<string, string> symbolTable;
string l_value_name;
string r_value_built;
string current_term_str;

bool term_active = false;
bool has_slice_mod = false;
bool has_power_mod = false;

bool is_prefix_slice = false;
bool is_suffix_slice = false;
int slice_param1 = -1;
int slice_param2 = -1;

int power_val = 1;
int line_number = 1;

void process_current_term();
void reset_line_state();
string apply_slicing(string s);
string apply_power(string s, int count);

void reset_term_state() {
    current_term_str.clear();
    term_active = false;
    has_slice_mod = false;
    has_power_mod = false;
    is_prefix_slice = false;
    is_suffix_slice = false;
    slice_param1 = -1;
    slice_param2 = -1;
    power_val = 1;
}

void reset_line_state() {
    l_value_name.clear();
    r_value_built.clear();
    reset_term_state();
}

void process_current_term() {
    if (!term_active) return;
    string temp = apply_slicing(current_term_str);
    r_value_built += apply_power(temp, power_val);
    reset_term_state();
}

string apply_slicing(string s) {
    if (!has_slice_mod) return s;
    int n = s.length();
    if (is_prefix_slice) {
        if (slice_param1 < 0 || slice_param1 > n) return s;
        return s.substr(0, slice_param1);
    }
    if (is_suffix_slice) {
        if (slice_param1 < 0 || slice_param1 > n) return s;
        int start_pos = max(0, n - slice_param1);
        return s.substr(start_pos);
    }
    if (slice_param1 < 0 || slice_param1 >= n || slice_param2 < slice_param1) return "";
    int end_pos = min(n - 1, slice_param2);
    return s.substr(slice_param1, end_pos - slice_param1 + 1);
}

string apply_power(string s, int count) {
    string result = "";
    for (int i = 0; i < count; ++i) result += s;
    return result;
}

%}

%option noyywrap
%x LVALUE_SEEN RVALUE SLICE POWER ERROR

IDENTIFIER [a-zA-Z_][a-zA-Z0-9_]*
LITERAL    [a-zA-Z]+
NUMBER     [0-9]+

%%

<INITIAL>\n                  { line_number++; }
<INITIAL>[ \t]+              { }
<INITIAL>{IDENTIFIER}        { l_value_name = yytext; BEGIN(LVALUE_SEEN); }
<INITIAL>"="                 { fprintf(stderr, "*** Invalid lvalue: Line %d cannot be processed\n", line_number); BEGIN(ERROR); }
<INITIAL>.                   { fprintf(stderr, "*** Invalid character '%c' found. Line %d cannot be processed\n", *yytext, line_number); BEGIN(ERROR); }

<LVALUE_SEEN>[ \t]+          { }
<LVALUE_SEEN>"="              { BEGIN(RVALUE); }
<LVALUE_SEEN>\n              { fprintf(stderr, "*** Assignment operator missing: Line %d cannot be processed\n", line_number); reset_line_state(); line_number++; BEGIN(INITIAL); }
<LVALUE_SEEN>{IDENTIFIER}    { fprintf(stderr, "*** Invalid lvalue: Line %d cannot be processed\n", line_number); BEGIN(ERROR); }
<LVALUE_SEEN>.               { fprintf(stderr, "*** Invalid character '%c' found. Line %d cannot be processed\n", *yytext, line_number); BEGIN(ERROR); }

<RVALUE>\n                   {
                                if (!term_active && r_value_built.empty()) {
                                    fprintf(stderr, "*** No r-value: Line %d cannot be processed\n", line_number);
                                } else {
                                    process_current_term();
                                    symbolTable[l_value_name] = r_value_built;
                                    printf("+++ Line %d processed: %s is set to \"%s\"\n", line_number, l_value_name.c_str(), r_value_built.c_str());
                                }
                                reset_line_state();
                                line_number++;
                                BEGIN(INITIAL);
                             }
<RVALUE>"."                  { process_current_term(); }
<RVALUE>"["                  {
                                if (!term_active) { fprintf(stderr, "*** No string argument: Line %d cannot be processed\n", line_number); BEGIN(ERROR); }
                                else if (has_slice_mod || has_power_mod) { fprintf(stderr, "*** Invalid range selector: Line %d cannot be processed\n", line_number); BEGIN(ERROR); }
                                else { BEGIN(SLICE); }
                             }
<RVALUE>"^"                  {
                                if (!term_active) { fprintf(stderr, "*** No string argument before '^': Line %d cannot be processed\n", line_number); BEGIN(ERROR); }
                                else if (has_power_mod) { fprintf(stderr, "*** Invalid exponent specifier: Line %d cannot be processed\n", line_number); BEGIN(ERROR); }
                                else { BEGIN(POWER); }
                             }
<RVALUE>[ \t]+               { }
<RVALUE>{LITERAL}            {
                                if (term_active) { fprintf(stderr, "*** Invalid string \"%s\" in rvalue: Line %d cannot be processed\n", yytext, line_number); BEGIN(ERROR); }
                                else { current_term_str = yytext; term_active = true; }
                             }
<RVALUE>"$"{IDENTIFIER}      {
                                if (term_active) { fprintf(stderr, "*** Invalid string \"%s\" in rvalue: Line %d cannot be processed\n", yytext, line_number); BEGIN(ERROR); }
                                else {
                                    string var = string(yytext + 1);
                                    if (symbolTable.count(var)) {
                                        current_term_str = symbolTable[var];
                                    } else {
                                        fprintf(stderr, "*** Reference to undefined variable \"%s\"\n", var.c_str());
                                        current_term_str = "";
                                    }
                                    term_active = true;
                                }
                             }
<RVALUE>.                    { fprintf(stderr, "*** Invalid character '%c' found. Line %d cannot be processed\n", *yytext, line_number); BEGIN(ERROR); }

<SLICE>"<"                   { is_prefix_slice = true; }
<SLICE>">"                   { is_suffix_slice = true; }
<SLICE>{NUMBER}              {
                                if (slice_param1 == -1) { slice_param1 = slice_param2 = atoi(yytext); }
                                else { slice_param2 = atoi(yytext); }
                             }
<SLICE>","                   { }
<SLICE>"]"                   {
                                if(slice_param1 == -1) { fprintf(stderr, "*** Invalid character ']' found. Line %d cannot be processed\n", line_number); BEGIN(ERROR); }
                                else { has_slice_mod = true; BEGIN(RVALUE); }
                             }
<SLICE>[ \t]+                { }
<SLICE>.                     { fprintf(stderr, "*** Invalid character '%c' found. Line %d cannot be processed\n", *yytext, line_number); BEGIN(ERROR); }

<POWER>{NUMBER}              { power_val = atoi(yytext); has_power_mod = true; BEGIN(RVALUE); }
<POWER>[ \t]+                { }
<POWER>.                     { fprintf(stderr, "*** Invalid character '%c' found. Line %d cannot be processed\n", *yytext, line_number); BEGIN(ERROR); }

<ERROR>[^\n]* { }
<ERROR>"\n"                  { reset_line_state(); line_number++; BEGIN(INITIAL); }

%%

int main(int argc, char *argv[]) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("Error opening file");
            return 1;
        }
    }
    yylex();
    return 0;
}
