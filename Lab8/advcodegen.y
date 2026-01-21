%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
void yyerror(char *);

#include "advcodegen.h" 

%}

%union {
    int intconst;
    double fltconst; 
    char* str;
    struct {
        int type_idx;
        int st_idx;
    } type;
    Addr* addr;
    struct {
        List *truelist;
        List *falselist;
    } bool;
    struct {
        List *nextlist;
    } stmt;
    int instr;
}

%token <intconst> INTCONST 
%token <fltconst> FLTCONST
%token <str> ID
%token STRUCT LNG INT FLT DBL

%token IF ELSE WHILE
%token <str> RELOP
%token BOOL_OR BOOL_AND BOOL_NOT

%right '='
%left BOOL_OR
%left BOOL_AND
%left RELOP
%left '+' '-'
%left '*' '/' '%'
%right BOOL_NOT
/* %nonassoc UMINUS */
%nonassoc IF     
%nonassoc ELSE

%type <type> BASIC DIM N_DECL VAR PROPGATE_TYPE_1 PROPGATE_TYPE_2 M_START N_START
%type <type> M_STRUCT_END M_DECL VARLIST M_STRUCT_BEGIN M_STRUCT 
%type <addr> EXPR TERM FACTOR ITEM SMPLITEM AREF ASGN
%type <type> M_ST_IDX_GLOBAL M_ST_IDX_MEMBER 

%type <bool> BOOL
%type <stmt> STMT STMTLIST N IF_STMT IF_ELSE_STMT WHILE_STMT
%type <instr> M

%%

PROG
    : M_START DECLIST PRINT_TABLES STMTLIST
      { 
          backpatch($4.nextlist, get_next_instr()); 
      }
    ;

PRINT_TABLES
    : {
          printf("\n+++ All declarations read\n\n");
          print_tt();
          print_st();
      }
    ;

/* Declarations */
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
    : BASIC M_DECL VARLIST ';'
    | STRUCT ID M_STRUCT VARLIST ';'
    | STRUCT ID '{' M_STRUCT_BEGIN DECLIST '}' M_STRUCT_END VARLIST ';'
    | STRUCT ID '{' M_STRUCT_BEGIN DECLIST '}' M_STRUCT_END ';'
    ;

M_DECL 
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
    | VARLIST ',' N_DECL VAR 
    ;

N_DECL 
    : { $$ = $<type>-2; }
    ;

VAR
    :ID PROPGATE_TYPE_1 DIM
      {
          $$ = $<type>3;
          add_symbol_to_st($1, $$.type_idx,$$.st_idx);
      }
    ;

PROPGATE_TYPE_1
    : { $$ = $<type>-1; }
    ;

DIM
    : '[' INTCONST ']' PROPGATE_TYPE_2 DIM
      {
          int inner = $<type>5.type_idx;
          int d = $<intconst>2;
          $$.type_idx = add_array_type_to_tt(inner, d);
          $$.st_idx=$<type>0.st_idx;
      }
    | { $$ = $<type>0; }
    ;

PROPGATE_TYPE_2
    : { $$ = $<type>-3; }
    ;
    
BASIC
    : INT   { $$.type_idx = 0; $$.st_idx = $<type>0.st_idx; }
    | LNG   { $$.type_idx = 1; $$.st_idx = $<type>0.st_idx; }
    | FLT   { $$.type_idx = 2; $$.st_idx = $<type>0.st_idx; }
    | DBL   { $$.type_idx = 3; $$.st_idx = $<type>0.st_idx; }
    ;
/*End Declarations */


/*Assignments and Statements*/
M_ST_IDX_GLOBAL
    : { $$.st_idx = 0; } 
    ;

M_ST_IDX_MEMBER
    : {
        int base_type_idx = $<addr>-1->type;
        if (base_type_idx < 0 || TT[base_type_idx].cat != STRUCTURE) {
            yyerror("Request for member in non-structure type");
            $$.st_idx = -1;
        } else {
            $$.st_idx = TT[base_type_idx].ref_type_idx;
        }
    }
    ;

M   : { $$ = get_next_instr(); } ;

/* Marker N: unconditional jump */
N   : {
        $$.nextlist = makelist(get_next_instr());
        gen_instr("       goto"); 
        set_leader(get_next_instr());
    } 
    ;

STMTLIST
    : STMTLIST M STMT 
      { 
          backpatch($1.nextlist, $2);
          $$.nextlist = $3.nextlist;
      }
    | /* empty */ { $$.nextlist = NULL; }
    ;

STMT
    : ASGN { $$.nextlist = NULL; }
    | IF_STMT { $$.nextlist = $1.nextlist; }
    | IF_ELSE_STMT { $$.nextlist = $1.nextlist; }
    | WHILE_STMT { $$.nextlist = $1.nextlist; }
    ;

IF_STMT
    : IF '(' BOOL ')' M '{' STMTLIST '}'
      {
          backpatch($3.truelist, $5);
          $$.nextlist = merge($3.falselist, $7.nextlist);
      }
    ;

IF_ELSE_STMT
    : IF '(' BOOL ')' M '{' STMTLIST '}' N ELSE M '{' STMTLIST '}'
      {
          backpatch($3.truelist, $5);
          backpatch($3.falselist, $11);
          $$.nextlist = merge($7.nextlist, $9.nextlist);
          $$.nextlist = merge($$.nextlist, $13.nextlist);
      }
    ;
    
WHILE_STMT
    : WHILE M '(' BOOL ')' M '{' STMTLIST '}'
      {
          backpatch($8.nextlist, $2);
          backpatch($4.truelist, $6);
          $$.nextlist = $4.falselist;
          gen_instr("       goto %d", $2);
          set_leader(get_next_instr());
      }
    ;

BOOL
    : BOOL BOOL_OR M BOOL
      {
          backpatch($1.falselist, $3);
          $$.truelist = merge($1.truelist, $4.truelist);
          $$.falselist = $4.falselist;
      }
    | BOOL BOOL_AND M BOOL
      {
          backpatch($1.truelist, $3);
          $$.truelist = $4.truelist;
          $$.falselist = merge($1.falselist, $4.falselist);
      }
    | BOOL_NOT BOOL
      {
          $$.truelist = $2.falselist;
          $$.falselist = $2.truelist;
      }
    | '(' BOOL ')'
      { $$ = $2; }
    | EXPR RELOP EXPR
      {
          gen_comparison($1, $3, $2, &$$.truelist, &$$.falselist);
          free($2); 
      }
    ;

ASGN
    : ITEM '=' EXPR ';'
    {
        gen_store($1, $3);
    }
    ;

EXPR
    : EXPR '+' TERM
    {
        $$ = gen_arithmetic($1, $3, "+", 0); // 0 = not integer only
    }
    | EXPR '-' TERM
    {
        $$ = gen_arithmetic($1, $3, "-", 0);
    }
    | TERM { $$ = $1; }
    ;

TERM
    : TERM '*' FACTOR
    {
        $$ = gen_arithmetic($1, $3, "*", 0);
    }
    | TERM '/' FACTOR
    {
        $$ = gen_arithmetic($1, $3, "/", 0);
    }
    | TERM '%' FACTOR
    {
        $$ = gen_arithmetic($1, $3, "%", 1); // 1 = integer only
    }
    | FACTOR { $$ = $1; }
    ;

FACTOR
    : INTCONST
    {
        $$ = new_addr();
        $$->type = 0; // INT
        $$->category = CAT_INTCONST;
        $$->value.intconst = $1;
    }
    | FLTCONST
    {
        $$ = new_addr();
        $$->type = 3; // DBL
        $$->category = CAT_FLTCONST;
        $$->value.dblconst = $1;
    }
    | ITEM { $$ = $1; } 
    | '(' EXPR ')' { $$ = $2; }
    ;

ITEM 
    : M_ST_IDX_GLOBAL SMPLITEM
    {
        $$ = $2;
        int st_idx = $1.st_idx;
        $$->st_idx = st_idx;

        if ($$->name) { // It was a simple ID, resolve it now
            Addr* sym = find_symbol($$->name, st_idx);
            free($$->name); $$->name = NULL;
            if (!sym) {
                yyerror("Undeclared variable");
                $$->type = -1;
            } else {
                $$->type = sym->type;
                $$->category = CAT_OFFSET;
                $$->offset = sym->offset;
                free(sym);
            }
        }
    }
    | ITEM '.' M_ST_IDX_MEMBER SMPLITEM
    {
        Addr* base = $1;
        Addr* field = $4;
        int st_idx = $3.st_idx;
        field->st_idx = st_idx;
        
        if (st_idx < 0) { 
            $$ = new_addr(); $$->type = -1;
            free(base); free(field);
        } else {
            if (field->name) { // It was 'base.ID', resolve ID
                Addr* sym = find_symbol(field->name, st_idx);
                free(field->name); field->name = NULL;
                if (!sym) {
                    yyerror("No such member in struct");
                    field->type = -1;
                } else {
                    field->type = sym->type;
                    field->category = CAT_OFFSET;
                    field->offset = sym->offset;
                    free(sym);
                }
            }

            if (field->type < 0) {
                $$ = new_addr(); $$->type = -1;
                free(base); free(field);
            } else {
                int t_final_addr = new_temp();
                $$ = new_addr();
                $$->type = field->type;
                $$->category = CAT_TOFFSET;
                $$->value.temp_no = t_final_addr;
                $$->st_idx = st_idx;
                
                char base_str[30];
                if (base->category == CAT_OFFSET) {
                    sprintf(base_str, "%d", base->offset);
                } else if (base->category == CAT_TOFFSET) {
                    sprintf(base_str, "t%d", base->value.temp_no);
                } else {
                     yyerror("Invalid base for member access");
                }

                char field_str[30];
                if (field->category == CAT_OFFSET) {
                    sprintf(field_str, "%d", field->offset);
                } else if (field->category == CAT_TOFFSET) {
                    sprintf(field_str, "t%d", field->value.temp_no);
                } else {
                     yyerror("Invalid field for member access");
                }

                gen_instr("[int] t%d = %s + %s", t_final_addr, base_str, field_str);
                
                free(base); free(field);
            }
        }
    }
    ;

SMPLITEM
    : ID
    {
        $$ = new_addr();
        $$->name = $1;
    }
    | AREF
    {
        $$ = $1; 
    }
    ;

AREF
    : AREF '[' EXPR ']'
    {
        Addr* base = $1;
        Addr* index = $3;

        if (base->type < 0 || TT[base->type].cat != ARRAY) {
            yyerror("Subscripted value is not an array");
            $$ = new_addr(); $$->type = -1;
            free(base); free(index);
        } else {
            int elem_type_idx = TT[base->type].ref_type_idx;
            int elem_size = TT[elem_type_idx].width;
            
            Addr* index_final = convert_to_temp(index, 0); // Convert index to int
            
            char index_str[50];
            get_operand_str(index_final, index_str);
            
            int t_offset = new_temp();
            gen_instr("[int] t%d = %s * %d", t_offset, index_str, elem_size);
            
            int t_final = new_temp();
            char base_str[50];
            // Base of an AREF is always a TOFFSET (temp) from a previous calc
            sprintf(base_str, "t%d", base->value.temp_no); 
            
            gen_instr("[int] t%d = %s + t%d", t_final, base_str, t_offset);
            
            $$ = new_addr();
            $$->type = elem_type_idx;
            $$->category = CAT_TOFFSET;
            $$->value.temp_no = t_final;

            free(base);
            free(index);
            if (index_final != index) free(index_final);
        }
    }
    | ID '[' EXPR ']'
    {
        char* id_name = $1; 
        int st_idx = $<type>0.st_idx; 
        Addr* index = $3;
        
        Addr* sym = find_symbol(id_name, st_idx);
        
        if (!sym) {
            char msg[100];
            sprintf(msg, "Undeclared array variable '%s'", id_name);
            yyerror(msg);
            $$ = new_addr(); $$->type = -1;
            free(index);
        } else if (TT[sym->type].cat != ARRAY) {
            yyerror("Subscripted value is not an array");
            $$ = new_addr(); $$->type = -1;
            free(sym); free(index);
        } else {
            int elem_type_idx = TT[sym->type].ref_type_idx;
            int elem_size = TT[elem_type_idx].width; 
            int base_offset = sym->offset;

            Addr* index_final = convert_to_temp(index, 0); // Convert index to int
            
            char index_str[50];
            get_operand_str(index_final, index_str);
            
            int t_offset = new_temp();
            gen_instr("[int] t%d = %s * %d", t_offset, index_str, elem_size);
            
            int t_final = new_temp();
            gen_instr("[int] t%d = %d + t%d", t_final, base_offset, t_offset);
            
            $$ = new_addr();
            $$->type = elem_type_idx;
            $$->category = CAT_TOFFSET;
            $$->value.temp_no = t_final;

            free(sym);
            free(index); 
            if (index_final != index) free(index_final);
        }
        free(id_name);
    }
    ;
/* End Assignments and Statements*/

%%

void yyerror(char *msg) {
    fprintf(stderr, "*** Error: %s\n", msg);
    exit(1);
}