%{
#include "y.tab.h" 
#include <string.h>
%}

%x RVALUE

IDENTIFIER [a-zA-Z_][a-zA-Z0-9_]*
LITERAL [a-zA-Z]+
NUMBER [0-9]+

%%

[ \t]+              { /* Skip whitespace */ }

{IDENTIFIER}        { yylval.str = strdup(yytext); return ID; }
"="                 { BEGIN(RVALUE); return '='; }
"\n"                { /* Absorb blank lines */ }


<RVALUE>{LITERAL}   { yylval.str = strdup(yytext); return STR; }
<RVALUE>{NUMBER}    { yylval.num = atoi(yytext); return NUM; }
<RVALUE>"$"{IDENTIFIER} { yylval.str = strdup(yytext + 1); return REF; }

<RVALUE>[+\-^<>()\[\],] { return yytext[0]; }
<RVALUE>[ \t]+      { /* Skip whitespace */ }

<RVALUE>"\n"        { BEGIN(INITIAL); return '\n'; }


.                   { fprintf(stderr, "Warning: Invalid character '%s'\n", yytext); }

%%

int yywrap() {
    return 1;
}