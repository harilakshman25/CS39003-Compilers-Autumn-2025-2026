%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
void yyerror(char *);

typedef enum {
    PREFIX,      // [<m]
    SUFFIX,      // [>m]
    SINGLE_INDEX,// [m]
    SUBSTRING    // [m,n]
} RangeType;

struct _range {
    RangeType type;
    int m;
    int n;
};

typedef struct {
   char *id;
   char *str;
} stpair;

stpair ST[4096];
int nstentry = 0;

char* STload(char* id);
void STstore(char* id, char* str);
char* repeat_string(char* str, int num);
char* add_strings(char* str1, char* str2);
char* sub_strings(char* str1, char* str2);
char* index_string(char* str, struct _range *range);

%}

%union {
    int num;
    char* str;
    struct _range* range;
}

%token <num> NUM
%token <str> STR ID REF

%type <str> EXPR TERM BASE
%type <num> XPNT
%type <range> RANGE

%%

PROG  : /* empty */
      | PROG LINE '\n' { }
      ;

LINE  : ID '=' EXPR { 
            STstore($1, $3);
            printf("\tStored %s = %s\n", $1, $3);
            free($1); 
            free($3); 
      }
      ;

EXPR  : EXPR '+' TERM { $$ = add_strings($1, $3); free($1); free($3); }
      | EXPR '-' TERM { $$ = sub_strings($1, $3); free($1); free($3); }
      | TERM          { $$ = $1; }
      ;

TERM  : TERM '[' RANGE ']' { $$ = index_string($1, $3); free($1); free($3); }
      | TERM '^' XPNT      { $$ = repeat_string($1, $3); free($1); }
      | BASE               { $$ = $1; }
      ;

BASE  : STR          { $$ = $1; }
      | REF          { $$ = STload($1); free($1); }
      | '(' EXPR ')' { $$ = $2; }
      ;

RANGE : NUM { 
            $$ = (struct _range*)malloc(sizeof(struct _range));
            $$->type = SINGLE_INDEX;
            $$->m = $1;
        }
      | NUM ',' NUM { 
            $$ = (struct _range*)malloc(sizeof(struct _range));
            $$->type = SUBSTRING;
            $$->m = $1;
            $$->n = $3;
        }
      | '<' NUM { 
            $$ = (struct _range*)malloc(sizeof(struct _range));
            $$->type = PREFIX;
            $$->m = $2;
        }
      | '>' NUM { 
            $$ = (struct _range*)malloc(sizeof(struct _range));
            $$->type = SUFFIX;
            $$->m = $2;
        }
      ;

XPNT  : NUM { $$ = $1; }
      ;

%%

void yyerror(char *msg) {
   fprintf(stderr, "*** Error: %s\n", msg);
}