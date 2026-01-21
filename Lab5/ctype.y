%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
void yyerror(char *);

void init_tt();
int add_pointer_type_to_tt(int ref_type_idx);
int add_array_type_to_tt(int ref_type_idx, int dim);
void print_tt();
void add_symbol_to_st(char* name, int type_idx);
void print_st();
%}

%union {
    int num;
    char* str;
    int type;
}

%token <num> NUM
%token <str> ID
%token VOID UCHR CHR SRT USRT LNG ULNG UINT INT FLT DBL 

%type <type> BASIC DIM M N VAR PROPGATE_PTR_APPLIED_1 PROPGATE_PTR_APPLIED_2 APPLY_PTR

%%

PROG 
    : DECLIST 
      { 
          printf("+++ All declarations read\n\n"); 
          print_tt(); 
          print_st(); 
      } 
    ;

DECLIST 
    : DECLIST DECL 
    | DECL 
    ;

DECL 
    : BASIC M VARLIST ';' 
    ; 
   
// Collects the type from BASIC and sends it down
M 
    : { $$ = $<type>0; } 
    ;

VARLIST 
    : VAR
    | VARLIST ',' N VAR
    ;

N 
    : { $$ = $<type>-2; } 
    ;

VAR 
    : '*' APPLY_PTR VAR
      { 
          $$ = $<type>3; 
      }
    | ID PROPGATE_PTR_APPLIED_1 DIM
      { 
          $$ = $<type>3; 
          add_symbol_to_st($1, $$); 
      }
    ;


// This takes the applied pointer type from the last APPLY_PTR for passing down the dimension 
PROPGATE_PTR_APPLIED_1 
    : { $$ = $<type>-1; } 
    ; 

// The basic type comes from the M marker non-terminal for the first variable 
// and from the N marker non-terminal for the following variables. 
// A pointer is applied and passed to the right, and another pointer is applied again and sent to the right, and so on, 
// until it reaches ID. 
// The stack would look something like * APPLY_PTR * APPLY_PTR ... ID  
APPLY_PTR 
    : { $$ = add_pointer_type_to_tt($<type>-1); } 
    ;

// The stack here would look something like 
// PROPGATE_PTR_APPLIED_1 [ NUM ] PROPGATE_PTR_APPLIED_2 [ NUM ] PROPGATE_PTR_APPLIED_2, until ',' or ';' is reached. 
// The applied pointer type from PROPGATE_PTR_APPLIED_1 is passed to the right unaffected to PROPGATE_PTR_APPLIED_2 
// and continues unaffected down to epsilon, and then the array type is applied and propagated up.
DIM 
    : '[' NUM ']' PROPGATE_PTR_APPLIED_2 DIM
      { 
          int inner = $<type>5; 
          int d = $<num>2; 
          $$ = add_array_type_to_tt(inner, d); 
      }
    | { $$ = $<type>0; } 
    ;

PROPGATE_PTR_APPLIED_2 
    : { $$ = $<type>-3; } 
    ;

BASIC 
    : VOID   { $$ = 0; }
    | UCHR   { $$ = 1; }
    | CHR    { $$ = 2; }
    | USRT   { $$ = 3; }
    | SRT    { $$ = 4; }
    | ULNG   { $$ = 5; }
    | LNG    { $$ = 6; }
    | UINT   { $$ = 7; }
    | INT    { $$ = 8; }
    | FLT    { $$ = 9; }
    | DBL    { $$ = 10; }
    ;

%%

void yyerror(char *msg) {
    fprintf(stderr, "*** Error: %s\n", msg);
    exit(1);
}
