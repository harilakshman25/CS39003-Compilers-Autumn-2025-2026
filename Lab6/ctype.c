#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "y.tab.h"

void yyerror(char *);

#define MAX_TYPES 100
#define MAX_SYMBOL_TABLES 20
#define MAX_SYMBOLS 100

typedef enum { BASIC, POINTER, ARRAY, STRUCTURE } TypeCategory;

typedef struct {
    TypeCategory cat;
    int width;
    int basetype_token; // For BASIC type
    int ref_type_idx;   // For POINTER, ARRAY, and STRUCTURE (holds ST index) 
    int dimension;      // For ARRAY
    char* name;         // For STRUCTURE tag name 
    int is_definition_complete; // Flag to track struct completion
} TTEntry;

typedef struct {
    char* name;
    int type_idx;
    int offset;
} STEntry;


TTEntry TT[MAX_TYPES];
STEntry ST[MAX_SYMBOL_TABLES][MAX_SYMBOLS];
int n_tt_entries = 0;
int n_st_entries[MAX_SYMBOL_TABLES] = {0};
int g_current_offset[MAX_SYMBOL_TABLES] = {0};

int g_st_count = 1; 
char* g_st_names[MAX_SYMBOL_TABLES]; 

int yyparse(void);
extern FILE *yyin;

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
        case STRUCTURE:
            printf("struct %s with symbol table %d", t.name, t.ref_type_idx);
            break;
    }
}


/* --- Type Table (TT) Functions --- */

void init_tt() {
    TT[0] = (TTEntry){BASIC, 0, VOID, 0, 0, NULL};
    TT[1] = (TTEntry){BASIC, sizeof(unsigned char), UCHR, 0, 0, NULL};
    TT[2] = (TTEntry){BASIC, sizeof(char), CHR, 0, 0, NULL};
    TT[3] = (TTEntry){BASIC, sizeof(unsigned short), USRT, 0, 0, NULL};
    TT[4] = (TTEntry){BASIC, sizeof(short), SRT, 0, 0, NULL};
    TT[5] = (TTEntry){BASIC, sizeof(unsigned long), ULNG, 0, 0, NULL};
    TT[6] = (TTEntry){BASIC, sizeof(long), LNG, 0, 0, NULL};
    TT[7] = (TTEntry){BASIC, sizeof(unsigned int), UINT, 0, 0, NULL};
    TT[8] = (TTEntry){BASIC, sizeof(int), INT, 0, 0, NULL};
    TT[9] = (TTEntry){BASIC, sizeof(float), FLT, 0, 0, NULL};
    TT[10] = (TTEntry){BASIC, sizeof(double), DBL, 0, 0, NULL};
    n_tt_entries = 11;
    g_st_names[0] = "main";
}

int add_pointer_type_to_tt(int ref_type_idx) {
    for (int i = 0; i < n_tt_entries; ++i) {
        if (TT[i].cat == POINTER && TT[i].ref_type_idx == ref_type_idx) return i;
    }
    int idx = n_tt_entries++;
    TT[idx] = (TTEntry){POINTER, sizeof(void*), 0, ref_type_idx, 0, NULL};
    return idx;
}

int add_array_type_to_tt(int ref_type_idx, int dim) {
    for (int i = 0; i < n_tt_entries; ++i) {
        if (TT[i].cat == ARRAY && TT[i].ref_type_idx == ref_type_idx && TT[i].dimension == dim) return i;
    }
    int idx = n_tt_entries++;
    TT[idx] = (TTEntry){ARRAY, dim * TT[ref_type_idx].width, 0, ref_type_idx, dim, NULL};
    return idx;
}


// Recursively checks if a type is valid to be used as a member inside a struct.
// It's illegal if the type contains a struct whose definition is not yet complete.
// This is legal only if the reference to the incomplete struct is a pointer or array of pointers.
int is_type_legal_inside_struct(int type_idx) {

    if (type_idx < 0 || type_idx >= n_tt_entries) return 1; // Not a real type, assume ok.

    TTEntry current_type = TT[type_idx];

    // Unwrap array types to get to the base type.
    while (current_type.cat == ARRAY) current_type = TT[current_type.ref_type_idx];

    // If the base type is a struct, check if its definition is complete.
    // Pointers of pointers are fine, as their size is known.
    if (current_type.cat == STRUCTURE)  return current_type.is_definition_complete;
    // It's a pointer, basic type, etc., which is always legal,  
    // because we already checked it's declaration start in the .y, the type of the struct must've entered to Type table
    return 1; 
}


int find_struct_type_by_name(char* name) {
    for (int i = 0; i < n_tt_entries; ++i) {
        if (TT[i].cat == STRUCTURE && TT[i].name != NULL && strcmp(TT[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int add_structure_type_to_tt(char* name, int st_idx) {
    if (find_struct_type_by_name(name) != -1) {
        fprintf(stderr, "*** Error: Duplicate structure tag '%s'\n", name);
        yyerror("");
    }
    int idx = n_tt_entries++;
    TT[idx] = (TTEntry){STRUCTURE, 0, 0, st_idx, 0, strdup(name), 0};
    g_st_names[st_idx] = strdup(name);
    return idx;
}

void update_structure_width(int type_idx) {
    if (type_idx < 0 || type_idx >= n_tt_entries || TT[type_idx].cat != STRUCTURE) return;
    int st_idx = TT[type_idx].ref_type_idx;
    int width = g_current_offset[st_idx];
    if (width % 4 != 0) width = (width / 4 + 1) * 4;
    TT[type_idx].width = width;
    TT[type_idx].is_definition_complete = 1; 
}

void print_tt() {
    printf("+++ %d types\n", n_tt_entries);
    for (int i = 0; i < n_tt_entries; ++i) {
        printf("\tType %3d:    width = %-4d    ", i, TT[i].width);
        print_type_recursive(i);
        printf("\n");
    }
}


/* --- Symbol Table (ST) Functions --- */

void add_symbol_to_st(char* name, int type_idx, int st_idx) {

    // SEMANTIC CHECK: If we are inside a struct definition (st_idx > 0),
    // ensure the member we are adding doesn't have an incomplete type.
    if (st_idx > 0) {
        if (!is_type_legal_inside_struct(type_idx)) {
            char struct_name[100] = "unknown";
            if (g_st_names[st_idx] != NULL) {
                strcpy(struct_name, g_st_names[st_idx]);
            }
            fprintf(stderr, "*** Error: Field '%s' in struct '%s' has an incomplete type.\n", name, struct_name);
            yyerror("Illegal recursive struct definition.");
        }
    }

    for (int i = 0; i < n_st_entries[st_idx]; ++i) {
        if (strcmp(ST[st_idx][i].name, name) == 0) {
            fprintf(stderr, "*** Error: Duplicate identifier '%s' in same scope\n", name);
            yyerror("");
        }
    }
    int idx = n_st_entries[st_idx]++;
    ST[st_idx][idx].name = strdup(name);
    ST[st_idx][idx].type_idx = type_idx;

    if (g_current_offset[st_idx] % 4 != 0) {
        g_current_offset[st_idx] = (g_current_offset[st_idx] / 4 + 1) * 4;
    }
    ST[st_idx][idx].offset = g_current_offset[st_idx];
    g_current_offset[st_idx] += TT[type_idx].width;
}

void print_st() {
    printf("\n");
    for (int i = 0; i < g_st_count; ++i) {
        if (i == 0) {
            printf("+++ Symbol table 0 [main]\n");
        } else {
            printf("+++ Symbol table %d [struct %s]\n", i, g_st_names[i]);
        }
        
        for (int j = 0; j < n_st_entries[i]; ++j) {
            int type_idx = ST[i][j].type_idx;
            int offset = ST[i][j].offset;
            int width = TT[type_idx].width;
            int end_offset = offset + width - 1;
            if (width == 0) end_offset = offset;

            printf("\t%-18s %-4d - %-11d type = %4d = ", ST[i][j].name, offset, end_offset, type_idx);
            print_type_recursive(type_idx);
            printf("\n");
        }
        
        int total_width = g_current_offset[i];
        if (total_width % 4 != 0) total_width = (total_width / 4 + 1) * 4;
        printf("\tTotal width = %d\n", total_width);
        if (i < g_st_count -1) printf("\n");
    }
}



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