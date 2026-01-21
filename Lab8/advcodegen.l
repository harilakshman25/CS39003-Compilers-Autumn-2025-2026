%{
#include "advcodegen.h"
#include "y.tab.h" 
#include <string.h>
extern YYSTYPE yylval;
%}

IDENTIFIER [a-zA-Z_][a-zA-Z0-9_]*
WS [ \t\n\r\f\v]+
num     [0-9]+
INTCONST [+-]?{num}
FLTCONST [+-]?({num}+"."{num}*)|({num}*"."{num}+)

%%

{WS}            { /* Skip whitespace */ }

"long"{WS}*"int"? { return LNG;  }
"int"       { return INT;  }
"float"     { return FLT;  }
"double"    { return DBL;  }
"struct"    { return STRUCT; }

"if"        { return IF; }
"else"      { return ELSE; }
"while"     { return WHILE; }

"||"        { return BOOL_OR; }
"&&"        { return BOOL_AND; }
"!"         { return BOOL_NOT; }

"=="        { yylval.str = strdup(yytext); return RELOP; }
"!="        { yylval.str = strdup(yytext); return RELOP; }
"<="        { yylval.str = strdup(yytext); return RELOP; }
">="        { yylval.str = strdup(yytext); return RELOP; }
"<"         { yylval.str = strdup(yytext); return RELOP; }
">"         { yylval.str = strdup(yytext); return RELOP; }

"+"         { return '+'; }
"-"         { return '-'; }
"*"         { return '*'; }
"/"         { return '/'; }
"%"         { return '%'; }
"("         { return '('; }
")"         { return ')'; }
"."         { return '.'; }
"="         { return '='; }

[*\[\],;{}]   { return yytext[0]; }

{INTCONST}            { yylval.intconst = atoi(yytext); return INTCONST; }
{FLTCONST}            { yylval.fltconst = atof(yytext); return FLTCONST; }

{IDENTIFIER}        { yylval.str = strdup(yytext); return ID; }

.           { fprintf(stderr, "Warning: Invalid character '%s'\n", yytext); }

%%

int yywrap() {
    return 1;
}