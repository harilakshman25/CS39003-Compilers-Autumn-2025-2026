%{
#include "y.tab.h" 
#include <string.h>
%}

IDENTIFIER [a-zA-Z_][a-zA-Z0-9_]*
WS [ \t\n\r\f\v]+
NUMBER [0-9]+

%%

{WS}            { /* Skip whitespace */ }

"unsigned"{WS}+"short"{WS}*"int"?   { return USRT; }
"short"{WS}*"int"?                  { return SRT;  }

"unsigned"{WS}+"long"{WS}*"int"?    { return ULNG; }
"long"{WS}*"int"?                   { return LNG;  }

"unsigned"{WS}+"int"?               { return UINT; }
"unsigned"{WS}+"char"               { return UCHR; }

"void"      { return VOID; }
"char"      { return CHR;  }
"int"       { return INT;  }
"float"     { return FLT;  }
"double"    { return DBL;  }
"struct"   { return STRUCT; }

[*\[\],;{}]   { return yytext[0]; }

{NUMBER}            { yylval.num = atoi(yytext); return NUM; }
{IDENTIFIER}        { yylval.str = strdup(yytext); return ID; }

.                   { fprintf(stderr, "Warning: Invalid character '%s'\n", yytext); }

%%

int yywrap() {
    return 1;
}