%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
void yyerror(char *);

#include "basiccodegen.h" 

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
}

%token <intconst> INTCONST 
%token <fltconst> FLTCONST
%token <str> ID
%token STRUCT LNG INT FLT DBL

%right '='
%left '+' '-'
%left '*' '/' '%'

%type <type> BASIC DIM N VAR PROPGATE_TYPE_1 PROPGATE_TYPE_2 M_START N_START
%type <type> M_STRUCT_END M VARLIST M_STRUCT_BEGIN M_STRUCT

%type <addr> EXPR TERM FACTOR ITEM SMPLITEM AREF ASGN
%type <type> M_ST_IDX_GLOBAL M_ST_IDX_MEMBER 
%type <addr> STMLIST STM 

%%

PROG
    : M_START DECLIST PRINT_TABLES STMLIST
    ;

PRINT_TABLES
    : {
          printf("\n+++ All declarations read\n\n");
          print_tt();
          print_st();
          printf("\n+++ 3-Address Code\n\n"); 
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


/* Assignments */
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

STMLIST
    : STMLIST STM
    | /* empty */ 
    ;

STM 
    : ASGN
    ;

ASGN
    : ITEM '=' EXPR ';'
    {
        Addr* lval = $1;
        Addr* rval = $3;

        if (lval->type < 0 || !is_numeric(lval->type)) {
            yyerror("Error: L-value is not of a numeric type");
            free(lval); free(rval);
            break;
        } 
        if (lval->category != CAT_OFFSET && lval->category != CAT_TOFFSET) {
            yyerror("Error: Invalid L-value, not a memory location");
            free(lval); free(rval);
            break;
        } 

        char lval_str[50];
        char* type_str = type_to_str(lval->type);
        int width = TT[lval->type].width;

        if (lval->category == CAT_OFFSET) {
            sprintf(lval_str, "MEM(%d,%d)", lval->offset, width);
        } else { // CAT_TOFFSET
            sprintf(lval_str, "MEM(t%d,%d)", lval->value.temp_no, width);
        }

        // Check if rval is a constant of the *exact* matching type
        if (rval->category == CAT_INTCONST && rval->type == lval->type) {
            printf("[%s] %s = %d\n\n", 
                type_str, lval_str, rval->value.intconst);
        } else if (rval->category == CAT_FLTCONST && rval->type == lval->type) {
            printf("[%s] %s = %.17f\n\n", 
                type_str, lval_str, rval->value.dblconst);
        } else {
            Addr* rval_loaded = load_to_temp(rval);
            Addr* rval_final_temp = convert_to_temp(rval_loaded, lval->type);
            printf("[%s] %s = t%d\n\n", 
                type_str, lval_str, rval_final_temp->value.temp_no);
            free(rval_loaded); free(rval_final_temp);
        }
        
        free(lval);
        free(rval);
    }
    ;

EXPR
    : EXPR '+' TERM
    {
        if (!is_numeric($1->type) || !is_numeric($3->type)) {
            yyerror("Invalid types for '+'");
            $$ = new_addr(); $$->type = -1; free($1); free($3);
            break;
        }
        Addr* left_loaded = load_to_temp($1);
        Addr* right_loaded = load_to_temp($3);
        int wider_type = get_wider_type(left_loaded->type, right_loaded->type);

        Addr* left = convert_to_temp(left_loaded, wider_type);
        Addr* right = convert_to_temp(right_loaded, wider_type);
        int result_temp = new_temp();

        char left_str[30], right_str[30];
        if (left->category == CAT_TEMP) sprintf(left_str, "t%d", left->value.temp_no);
        else if (left->category == CAT_INTCONST) sprintf(left_str, "%d", left->value.intconst);
        else if (left->category == CAT_FLTCONST) sprintf(right_str, "%.17f", left->value.dblconst);

        if (right->category == CAT_TEMP) sprintf(right_str, "t%d", right->value.temp_no);
        else if (right->category == CAT_INTCONST) sprintf(right_str, "%d", right->value.intconst);
        else if (right->category == CAT_FLTCONST) sprintf(right_str, "%.17f", right->value.dblconst);

        printf("[%s] t%d = %s + %s\n",
            type_to_str(wider_type), result_temp, left_str, right_str);

        $$ = new_addr();
        $$->type = wider_type;
        $$->category = CAT_TEMP;
        $$->value.temp_no = result_temp;
        
        if (left != $1) free(left);
        if (right != $3) free(right);
        free($1); free($3);
    }
    | EXPR '-' TERM
    {
        if (!is_numeric($1->type) || !is_numeric($3->type)) {
            yyerror("Invalid types for '-'");
            $$ = new_addr(); $$->type = -1; free($1); free($3);
            break;
        }
        Addr* left_loaded = load_to_temp($1);
        Addr* right_loaded = load_to_temp($3);
        int wider_type = get_wider_type(left_loaded->type, right_loaded->type);

        Addr* left = convert_to_temp(left_loaded, wider_type);
        Addr* right = convert_to_temp(right_loaded, wider_type);
        int result_temp = new_temp();

        char left_str[30], right_str[30];
        if (left->category == CAT_TEMP) sprintf(left_str, "t%d", left->value.temp_no);
        else if (left->category == CAT_INTCONST) sprintf(left_str, "%d", left->value.intconst);
        else if (left->category == CAT_FLTCONST) sprintf(left_str, "%.17f", left->value.dblconst);

        if (right->category == CAT_TEMP) sprintf(right_str, "t%d", right->value.temp_no);
        else if (right->category == CAT_INTCONST) sprintf(right_str, "%d", right->value.intconst);
        else if (right->category == CAT_FLTCONST) sprintf(right_str, "%.17f", right->value.dblconst);

        printf("[%s] t%d = %s - %s\n",
            type_to_str(wider_type), result_temp, left_str, right_str);
        
        $$ = new_addr();
        $$->type = wider_type;
        $$->category = CAT_TEMP;
        $$->value.temp_no = result_temp;
        
        if (left != $1) free(left);
        if (right != $3) free(right);
        free($1); free($3);
    }
    | TERM { $$ = $1; }
    ;

TERM
    : TERM '*' FACTOR
    {
        if (!is_numeric($1->type) || !is_numeric($3->type)) {
            yyerror("Invalid types for '*'");
            $$ = new_addr(); $$->type = -1; free($1); free($3);
            break;
        }
        Addr* left_loaded = load_to_temp($1);
        Addr* right_loaded = load_to_temp($3);
        int wider_type = get_wider_type(left_loaded->type, right_loaded->type);

        Addr* left = convert_to_temp(left_loaded, wider_type);
        Addr* right = convert_to_temp(right_loaded, wider_type);
        int result_temp = new_temp();

        char left_str[30], right_str[30];
        if (left->category == CAT_TEMP) sprintf(left_str, "t%d", left->value.temp_no);
        else if (left->category == CAT_INTCONST) sprintf(left_str, "%d", left->value.intconst);
        else if (left->category == CAT_FLTCONST) sprintf(left_str, "%.17f", left->value.dblconst);

        if (right->category == CAT_TEMP) sprintf(right_str, "t%d", right->value.temp_no);
        else if (right->category == CAT_INTCONST) sprintf(right_str, "%d", right->value.intconst);
        else if (right->category == CAT_FLTCONST) sprintf(right_str, "%.17f", right->value.dblconst);

        printf("[%s] t%d = %s * %s\n",
            type_to_str(wider_type), result_temp, left_str, right_str);
        
        $$ = new_addr();
        $$->type = wider_type;
        $$->category = CAT_TEMP;
        $$->value.temp_no = result_temp;
        
        if (left != $1) free(left);
        if (right != $3) free(right);
        free($1); free($3);
    }
    | TERM '/' FACTOR
    {
        if (!is_numeric($1->type) || !is_numeric($3->type)) {
            yyerror("Invalid types for '/'");
            $$ = new_addr(); $$->type = -1; free($1); free($3);
            break;
        }
        Addr* left_loaded = load_to_temp($1);
        Addr* right_loaded = load_to_temp($3);
        int wider_type = get_wider_type(left_loaded->type, right_loaded->type);

        Addr* left = convert_to_temp(left_loaded, wider_type);
        Addr* right = convert_to_temp(right_loaded, wider_type);
        int result_temp = new_temp();

        char left_str[30], right_str[30];
        if (left->category == CAT_TEMP) sprintf(left_str, "t%d", left->value.temp_no);
        else if (left->category == CAT_INTCONST) sprintf(left_str, "%d", left->value.intconst);
        else if (left->category == CAT_FLTCONST) sprintf(left_str, "%.17f", left->value.dblconst);

        if (right->category == CAT_TEMP) sprintf(right_str, "t%d", right->value.temp_no);
        else if (right->category == CAT_INTCONST) sprintf(right_str, "%d", right->value.intconst);
        else if (right->category == CAT_FLTCONST) sprintf(right_str, "%.17f", right->value.dblconst);

        printf("[%s] t%d = %s / %s\n",
            type_to_str(wider_type), result_temp, left_str, right_str);
        
        $$ = new_addr();
        $$->type = wider_type;
        $$->category = CAT_TEMP;
        $$->value.temp_no = result_temp;
        
        if (left != $1) free(left);
        if (right != $3) free(right);
        free($1); free($3);
    }
    | TERM '%' FACTOR
    {
        if (!is_integer($1->type) || !is_integer($3->type)) {
            yyerror("Error: Operands of % must be integer type");
            $$ = new_addr(); $$->type = -1; free($1); free($3);
            break;
        }
        Addr* left_loaded = load_to_temp($1);
        Addr* right_loaded = load_to_temp($3);
        int wider_type = get_wider_type(left_loaded->type, right_loaded->type);

        Addr* left = convert_to_temp(left_loaded, wider_type);
        Addr* right = convert_to_temp(right_loaded, wider_type);
        int result_temp = new_temp();

        char left_str[30], right_str[30];
        if (left->category == CAT_TEMP) sprintf(left_str, "t%d", left->value.temp_no);
        else if (left->category == CAT_INTCONST) sprintf(left_str, "%d", left->value.intconst);
        else if (left->category == CAT_FLTCONST) sprintf(left_str, "%.17f", left->value.dblconst);

        if (right->category == CAT_TEMP) sprintf(right_str, "t%d", right->value.temp_no);
        else if (right->category == CAT_INTCONST) sprintf(right_str, "%d", right->value.intconst);
        else if (right->category == CAT_FLTCONST) sprintf(right_str, "%.17f", right->value.dblconst);

        printf("[%s] t%d = %s %% %s\n",
            type_to_str(wider_type), result_temp, left_str, right_str);
        
        $$ = new_addr();
        $$->type = wider_type;
        $$->category = CAT_TEMP;
        $$->value.temp_no = result_temp;
        
        if (left != $1) free(left);
        if (right != $3) free(right);
        free($1); free($3);
    }
    | FACTOR { $$ = $1; }
    ;

FACTOR
    : INTCONST
    {
        $$ = new_addr();
        $$->type = 0; 
        $$->category = CAT_INTCONST;
        $$->value.intconst = $1;
    }
    | FLTCONST
    {
        $$ = new_addr();
        $$->type = 3; 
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
        // If name is NULL, it was an AREF and is already resolved
        // (relative to base 0, which is correct for global scope)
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
            break;
        }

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
        // If name is NULL, it was 'base.AREF', which is already resolved
        // (relative to struct base, i.e., offset 0)

        if (field->type < 0) {
            $$ = new_addr(); $$->type = -1;
            free(base); free(field);
            break;
        }

        // Combine base address and field address
        int t_final_addr = new_temp();
        $$ = new_addr();
        $$->type = field->type;
        $$->category = CAT_TOFFSET;
        $$->value.temp_no = t_final_addr;
        $$->st_idx = st_idx;

        // Get base address (either offset or toffset)
        char base_str[30];
        if (base->category == CAT_OFFSET) {
            sprintf(base_str, "%d", base->offset);
        } else if (base->category == CAT_TOFFSET) {
            sprintf(base_str, "t%d", base->value.temp_no);
        } else {
             yyerror("Invalid base for member access");
        }

        // Get field address (either offset or toffset)
        char field_str[30];
         if (field->category == CAT_OFFSET) {
            sprintf(field_str, "%d", field->offset);
        } else if (field->category == CAT_TOFFSET) {
            sprintf(field_str, "t%d", field->value.temp_no);
        } else {
             yyerror("Invalid field for member access");
        }

        printf("[int] t%d = %s + %s\n", t_final_addr, base_str, field_str);
        
        free(base); free(field);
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
        $$ = $1; // Pass up resolved AREF
    }
    ;

AREF
    : AREF '[' EXPR ']'
    {
        Addr* base = $1;
        Addr* index = $3;
        
        if (base->type < 0) {
            $$ = new_addr(); $$->type = -1;
            free(base); free(index);
            break;
        }
        if (TT[base->type].cat != ARRAY) {
            yyerror("Subscripted value is not an array");
            $$ = new_addr(); $$->type = -1;
            free(base); free(index);
            break;
        }

        int elem_type_idx = TT[base->type].ref_type_idx;
        int elem_size = TT[elem_type_idx].width;
        int base_addr_temp = base->value.temp_no;
        
        Addr* index_addr;
        if (index->category == CAT_INTCONST) {
            // Index is a constant, just make a copy to use
            index_addr = new_addr();
            *index_addr = *index;
        } else {
            // Index is complex, convert it to an int temp FIRST
            index_addr = convert_to_temp(index, 0); // 0 is INT
        }

        int t_offset = new_temp();

        if (index_addr->category == CAT_INTCONST) {
            printf("[int] t%d = %d * %d\n",
                t_offset, index_addr->value.intconst, elem_size);
        } else { // It must be CAT_TEMP
            printf("[int] t%d = t%d * %d\n", 
                t_offset, index_addr->value.temp_no, elem_size);
        }

        int t_final_addr = new_temp();
        printf("[int] t%d = t%d + t%d\n", 
            t_final_addr, base_addr_temp, t_offset);

        $$ = new_addr();
        $$->type = elem_type_idx;
        $$->category = CAT_TOFFSET;
        $$->value.temp_no = t_final_addr;

        free(base); 
        free(index);
        if (index_addr != index) free(index_addr); 
    }
    | ID '[' EXPR ']'
    {
        Addr* index = $3;
        int st_idx = $<type>0.st_idx; // Read st_idx from marker
        
        Addr* sym = find_symbol($1, st_idx);
        if (!sym) {
            char msg[100];
            sprintf(msg, "Undeclared array variable '%s'", $1);
            yyerror(msg);
            $$ = new_addr(); $$->type = -1;
            free(index);
            break;
        }
        if (TT[sym->type].cat != ARRAY) {
            yyerror("Subscripted value is not an array");
            $$ = new_addr(); $$->type = -1;
            free(sym); free(index);
            break;
        }

        int elem_type_idx = TT[sym->type].ref_type_idx;
        int elem_size = TT[elem_type_idx].width;
        int base_offset = sym->offset;

        Addr* index_addr;
        if (index->category == CAT_INTCONST) {
            // Index is a constant, just make a copy to use
            index_addr = new_addr();
            *index_addr = *index;
        } else {
            // Index is complex, convert it to an int temp FIRST
            index_addr = convert_to_temp(index, 0); // 0 is INT
        }

        int t_offset = new_temp();
        
        if (index_addr->category == CAT_INTCONST) {
            printf("[int] t%d = %d * %d\n",
                t_offset, index_addr->value.intconst, elem_size);
        } else { // It must be CAT_TEMP
            printf("[int] t%d = t%d * %d\n", 
                t_offset, index_addr->value.temp_no, elem_size);
        }

        int t_final_addr = new_temp();
        printf("[int] t%d = %d + t%d\n", 
            t_final_addr, base_offset, t_offset);

        $$ = new_addr();
        $$->type = elem_type_idx;
        $$->category = CAT_TOFFSET;
        $$->value.temp_no = t_final_addr;

        free(sym); 
        free(index); 
        if (index_addr != index) free(index_addr);
    }
    ;
/* End Assignments */

%%

void yyerror(char *msg) {
    fprintf(stderr, "*** Error: %s\n", msg);
    exit(1);
}
