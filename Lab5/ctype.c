#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "y.tab.h"

void yyerror(char *);

#define MAX_TYPES 100
#define MAX_SYMBOLS 100


typedef enum { BASIC, POINTER, ARRAY } TypeCategory;

typedef struct {
    TypeCategory cat;
    int width;
    int basetype_token;
    int ref_type_idx;
    int dimension;
} TTEntry;

typedef struct {
    char* name;
    int type_idx;
    int offset;
} STEntry;


TTEntry TT[MAX_TYPES];
STEntry ST[MAX_SYMBOLS];
int n_tt_entries = 0;
int n_st_entries = 0;
int g_current_offset = 0;

int yyparse(void);
extern FILE *yyin;

/* --- Helper Function to Print a Type --- */
void print_type_recursive(int type_idx) {
    if (type_idx < 0 || type_idx >= n_tt_entries) {
        printf("invalid_type");
        return;
    }
    TTEntry t = TT[type_idx];
    switch (t.cat) {
        case BASIC:
            switch (t.basetype_token) {
                case VOID: printf("void"); break;
                case UCHR: printf("unsigned char"); break;
                case CHR:  printf("char"); break;
                case SRT:  printf("short"); break;
                case USRT: printf("unsigned short"); break;
                case LNG:  printf("long"); break;
                case ULNG: printf("unsigned long"); break;
                case UINT: printf("unsigned int"); break;
                case INT:  printf("int"); break;
                case FLT:  printf("float"); break;
                case DBL:  printf("double"); break;
            }
            break;
        case POINTER:
            printf("pointer(");
            print_type_recursive(t.ref_type_idx);
            printf(")");
            break;
        case ARRAY:
            printf("array(%d, ", t.dimension);
            print_type_recursive(t.ref_type_idx);
            printf(")");
            break;
    }
}


/* --- Type Table (TT) Functions --- */

void init_tt() {
    TT[0] = (TTEntry){BASIC, 0, VOID};
    TT[1] = (TTEntry){BASIC, sizeof(unsigned char), UCHR};
    TT[2] = (TTEntry){BASIC, sizeof(char), CHR};
    TT[3] = (TTEntry){BASIC, sizeof(unsigned short), USRT};
    TT[4] = (TTEntry){BASIC, sizeof(short), SRT};
    TT[5] = (TTEntry){BASIC, sizeof(unsigned long), ULNG};
    TT[6] = (TTEntry){BASIC, sizeof(long), LNG};
    TT[7] = (TTEntry){BASIC, sizeof(unsigned int), UINT};
    TT[8] = (TTEntry){BASIC, sizeof(int), INT};
    TT[9] = (TTEntry){BASIC, sizeof(float), FLT};
    TT[10] = (TTEntry){BASIC, sizeof(double), DBL};
    n_tt_entries = 11;
}

int add_pointer_type_to_tt(int ref_type_idx) {
    for (int i = 0; i < n_tt_entries; ++i) {
        if (TT[i].cat == POINTER && TT[i].ref_type_idx == ref_type_idx) return i;
    }
    int idx = n_tt_entries++;
    TT[idx] = (TTEntry){POINTER, sizeof(void*), 0, ref_type_idx, 0};
    return idx;
}

int add_array_type_to_tt(int ref_type_idx, int dim) {
    for (int i = 0; i < n_tt_entries; ++i) {
        if (TT[i].cat == ARRAY && TT[i].ref_type_idx == ref_type_idx && TT[i].dimension == dim) return i;
    }
    int idx = n_tt_entries++;
    TT[idx] = (TTEntry){ARRAY, dim * TT[ref_type_idx].width, 0, ref_type_idx, dim};
    return idx;
}

void print_tt() {
    printf("+++ %d types\n", n_tt_entries);
    for (int i = 0; i < n_tt_entries; ++i) {
        printf("\tType %3d: width = %-4d ", i, TT[i].width);
        print_type_recursive(i);
        printf("\n");
    }
}


/* --- Symbol Table (ST) Functions --- */

void add_symbol_to_st(char* name, int type_idx) {
    for (int i = 0; i < n_st_entries; ++i) {
        if (strcmp(ST[i].name, name) == 0) {
            fprintf(stderr, "*** Error: Duplicate identifier '%s'\n", name);
            yyerror("");
        }
    }
    int idx = n_st_entries++;
    ST[idx].name = strdup(name);
    ST[idx].type_idx = type_idx;
    if (g_current_offset % 4 != 0) g_current_offset = (g_current_offset / 4 + 1) * 4;
    ST[idx].offset = g_current_offset;
    g_current_offset += TT[type_idx].width;
}

void print_st() {
    printf("\n+++ Symbol table\n");
    for (int i = 0; i < n_st_entries; ++i) {
        int type_idx = ST[i].type_idx;
        int offset = ST[i].offset;
        int width = TT[type_idx].width;
        int end_offset = offset + width - 1;
        if (width == 0) end_offset = offset;

        printf("\t%-18s %-4d - %-11d type = %4d = ", ST[i].name, offset, end_offset, type_idx);
        print_type_recursive(type_idx);
        printf("\n");
    }
    if (g_current_offset % 4 != 0) g_current_offset = (g_current_offset / 4 + 1) * 4;
    printf("\tTotal width = %d\n", g_current_offset);
}


/* --- Main Function --- */

int main(int argc, char *argv[]) {
   if (argc > 1) {
       yyin = fopen(argv[1], "r");
       if (!yyin) {
           perror(argv[1]);
           return 1;
       }
   } else {
       fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
       return 1;
   }
   
   init_tt();
   
   yyparse();
   
   if (yyin) fclose(yyin);
   return 0;
}