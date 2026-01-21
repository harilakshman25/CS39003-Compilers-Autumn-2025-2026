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
void add_symbol_to_st(char* name, int type_idx, int st_idx);
void print_st();

int add_structure_type_to_tt(char* name, int st_idx);
void update_structure_width(int type_idx);
int find_struct_type_by_name(char* name);

extern int g_st_count;
%}

%union {
    int num;
    char* str;
    struct {
        int type_idx;
        int st_idx;
    } type;
}

%token <num> NUM
%token <str> ID
%token STRUCT VOID UCHR CHR SRT USRT LNG ULNG UINT INT FLT DBL

%type <type> BASIC DIM N VAR PROPGATE_PTR_APPLIED_1 PROPGATE_PTR_APPLIED_2 APPLY_PTR M_START N_START
%type <type> M_STRUCT_END M VARLIST M_STRUCT_BEGIN M_STRUCT

%%

PROG
    : M_START DECLIST
      {
          printf("+++ All declarations read\n\n");
          print_tt();
          print_st();
      }
    ;

M_START 
    : { 
        $$.st_idx = 0; 
        $$.type_idx = -1; 
      }
    ;


DECLIST
    : DECLIST N_START DECL
    | DECL
    ;

N_START
    : { $$=$<type>-1;  }
    ;

DECL
    : BASIC M VARLIST ';'
    | STRUCT ID M_STRUCT VARLIST ';'
    | STRUCT ID '{' M_STRUCT_BEGIN DECLIST '}' M_STRUCT_END VARLIST ';'
    | STRUCT ID '{' M_STRUCT_BEGIN DECLIST '}' M_STRUCT_END ';'
    ;

M
    : { $$= $<type>0; }
    ;

M_STRUCT
    : {
          int type_idx = find_struct_type_by_name($<str>0);
          if (type_idx < 0) {
              char msg[100];
              sprintf(msg, "Undeclared struct type '%s'", $<str>0);
              yyerror(msg);
          }

          $$.type_idx=type_idx;
          $$.st_idx=$<type>-2.st_idx;
      }
    ;


M_STRUCT_BEGIN
    : {
        int new_st_idx = g_st_count++;
        int type_idx = add_structure_type_to_tt($<str>-1,new_st_idx);
        $$.st_idx=new_st_idx;
        $$.type_idx=type_idx;
    }
    ;

M_STRUCT_END
    : {
        $$.type_idx=$<type>-2.type_idx;
        $$.st_idx=$<type>-6.st_idx;
        update_structure_width($$.type_idx);
      }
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
          add_symbol_to_st($1, $$.type_idx,$$.st_idx);
      }
    ;


PROPGATE_PTR_APPLIED_1
    : { $$ = $<type>-1; }
    ;

APPLY_PTR
    : { 
        $$.type_idx = add_pointer_type_to_tt($<type>-1.type_idx);
        $$.st_idx=$<type>-1.st_idx;
      }
    ;

DIM
    : '[' NUM ']' PROPGATE_PTR_APPLIED_2 DIM
      {
          int inner = $<type>5.type_idx;
          int d = $<num>2;
          $$.type_idx = add_array_type_to_tt(inner, d);
          $$.st_idx=$<type>0.st_idx;
      }
    | { $$ = $<type>0; }
    ;

PROPGATE_PTR_APPLIED_2
    : { $$ = $<type>-3; }
    ;

BASIC
    : VOID   { $$.type_idx = 0; $$.st_idx = $<type>0.st_idx; }
    | UCHR   { $$.type_idx = 1; $$.st_idx = $<type>0.st_idx; }
    | CHR    { $$.type_idx = 2; $$.st_idx = $<type>0.st_idx; }
    | USRT   { $$.type_idx = 3; $$.st_idx = $<type>0.st_idx; }
    | SRT    { $$.type_idx = 4; $$.st_idx = $<type>0.st_idx; }
    | ULNG   { $$.type_idx = 5; $$.st_idx = $<type>0.st_idx; }
    | LNG    { $$.type_idx = 6; $$.st_idx = $<type>0.st_idx; }
    | UINT   { $$.type_idx = 7; $$.st_idx = $<type>0.st_idx; }
    | INT    { $$.type_idx = 8; $$.st_idx = $<type>0.st_idx; }
    | FLT    { $$.type_idx = 9; $$.st_idx = $<type>0.st_idx; }
    | DBL    { $$.type_idx = 10; $$.st_idx = $<type>0.st_idx; }
    ;
%%

void yyerror(char *msg) {
    fprintf(stderr, "*** Error: %s\n", msg);
    exit(1);
}