%{
#include "tokens.h" 
%}


%x RVALUE

INDENTIFIER       [a-zA-Z_][a-zA-Z0-9_]*
LITERAL [a-zA-Z]+
NUMBER [0-9]+

%%


[ \t]+              { }
{INDENTIFIER}               { return ID; }
"="                 { BEGIN(RVALUE); return ASG; }
"\n"                { return EOL; }



<RVALUE>[ \t]+      { }
<RVALUE>{LITERAL} { return STR; }
<RVALUE>{NUMBER} { return NUM; }
<RVALUE>"$"{INDENTIFIER}    { return REF; } 
<RVALUE>"("         { return LPN; }
<RVALUE>")"         { return RPN; }
<RVALUE>"^"         { return CRT; }
<RVALUE>"."         { return DOT; }
<RVALUE>"\n"        { BEGIN(INITIAL); return EOL; } 


.                   { printf("Warning: Invalid character '%s'\n", yytext); }

%%

int yywrap() {
    return 1;
}
