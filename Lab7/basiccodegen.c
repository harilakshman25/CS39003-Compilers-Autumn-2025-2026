#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basiccodegen.h"
#include "y.tab.h"

void yyerror(char *);

#define MAX_TYPES 100
#define MAX_SYMBOL_TABLES 20
#define MAX_SYMBOLS 100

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
                case LNG:  printf("long"); break;
                case INT:  printf("int"); break;
                case FLT:  printf("float"); break;
                case DBL:  printf("double"); break;
            }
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
    TT[0] = (TTEntry){BASIC, sizeof(int), INT, 0, 0, NULL};
    TT[1] = (TTEntry){BASIC, sizeof(long), LNG, 0, 0, NULL};
    TT[2] = (TTEntry){BASIC, sizeof(float), FLT, 0, 0, NULL};
    TT[3] = (TTEntry){BASIC, sizeof(double), DBL, 0, 0, NULL};
    n_tt_entries = 4;
    g_st_names[0] = "main";
}

int add_array_type_to_tt(int ref_type_idx, int dim) {
    for (int i = 0; i < n_tt_entries; ++i) {
        if (TT[i].cat == ARRAY && TT[i].ref_type_idx == ref_type_idx && TT[i].dimension == dim) return i;
    }
    int idx = n_tt_entries++;
    TT[idx] = (TTEntry){ARRAY, dim * TT[ref_type_idx].width, 0, ref_type_idx, dim, NULL};
    return idx;
}

int is_type_legal_inside_struct(int type_idx) {
    if (type_idx < 0 || type_idx >= n_tt_entries) return 1; 
    TTEntry current_type = TT[type_idx];
    while (current_type.cat == ARRAY) current_type = TT[current_type.ref_type_idx];
    if (current_type.cat == STRUCTURE)  return current_type.is_definition_complete;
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


int g_temp_no = 0;

int new_temp() {
    return g_temp_no++;
}

Addr* new_addr() {
    Addr* addr = (Addr*)calloc(1, sizeof(Addr));
    if (!addr) {
        yyerror("Out of memory for new address");
        exit(1);
    }
    addr->type = -1;
    return addr;
}

Addr* find_symbol(char* name, int st_idx) {
    if (st_idx < 0 || st_idx >= g_st_count) return NULL;
    for (int i = 0; i < n_st_entries[st_idx]; ++i) {
        if (strcmp(ST[st_idx][i].name, name) == 0) {
            Addr* addr = new_addr();
            addr->type = ST[st_idx][i].type_idx;
            addr->category = CAT_OFFSET;
            addr->offset = ST[st_idx][i].offset;
            addr->st_idx = st_idx;
            return addr;
        }
    }
    return NULL;
}

char* type_to_str(int type_idx) {
    switch(type_idx) {
        case 0: return "int";
        case 1: return "lng";
        case 2: return "flt";
        case 3: return "dbl";
        default: return "unk";
    }
}

int is_numeric(int type_idx) {
    return (type_idx >= 0 && type_idx <= 3);
}

int is_integer(int type_idx) {
    return (type_idx == 0 || type_idx == 1);
}

int get_wider_type(int t1, int t2) {
    if (!is_numeric(t1) || !is_numeric(t2)) return -1;
    // Widening rules: int -> long -> float -> double
    //float + long -> double
    if (t1 == 3 || t2 == 3) return 3; // double
    if (t1 == 2 || t2 == 2) {
        if(t1==0 || t2==0) return 2; //float + int -> float
        return 3; // remaining double
    }
    if (t1 == 1 || t2 == 1) return 1; // long
    return 0; // int
}

char* get_conversion_op(int src, int dst) {
    if (src == dst) return "";
    if (src == 0 && dst == 1) return "(int2lng)";
    if (src == 0 && dst == 2) return "(int2flt)";
    if (src == 0 && dst == 3) return "(int2dbl)";
    if (src == 1 && dst == 0) return "(lng2int)";
    if (src == 1 && dst == 2) return "(lng2flt)";
    if (src == 1 && dst == 3) return "(lng2dbl)";
    if (src == 2 && dst == 0) return "(flt2int)";
    if (src == 2 && dst == 1) return "(flt2lng)";
    if (src == 2 && dst == 3) return "(flt2dbl)";
    if (src == 3 && dst == 0) return "(dbl2int)";
    if (src == 3 && dst == 1) return "(dbl2lng)";
    if (src == 3 && dst == 2) return "(dbl2flt)";
    return "(err_conv)";
}

// Loads any Addr into a new temporary (if it's not already one)
Addr* load_to_temp(Addr* addr) {
    if (addr->category == CAT_TEMP) {
        // Already a temp, just return a copy
        Addr* copy = new_addr();
        *copy = *addr;
        return copy;
    } else if (addr->category == CAT_INTCONST || addr->category == CAT_FLTCONST) {
        // Constants are immediates; no load needed, just return a copy
        Addr* copy = new_addr();
        *copy = *addr;
        return copy;
    }

    // Otherwise, assume offset or toffset; load to new temp
    int t = new_temp();
    char* type_str = type_to_str(addr->type);

    if (addr->category == CAT_OFFSET) {
        printf("[%s] t%d = MEM(%d,%d)\n", 
            type_str, t, addr->offset, TT[addr->type].width);
    } else if (addr->category == CAT_TOFFSET) {
        printf("[%s] t%d = MEM(t%d,%d)\n", 
            type_str, t, addr->value.temp_no, TT[addr->type].width);
    } else {
        yyerror("Unknown category in load_to_temp");
    }

    Addr* temp_addr = new_addr();
    temp_addr->type = addr->type;
    temp_addr->category = CAT_TEMP;
    temp_addr->value.temp_no = t;
    return temp_addr;
}

/// Converts any Addr to a *new* temporary of type dst_type
// OR returns a copy/load if the type already matches.
Addr* convert_to_temp(Addr* addr, int dst_type) {
    if (addr->type < 0) {
         yyerror("Trying to convert value of unknown type");
         Addr* dummy = new_addr();
         dummy->type = dst_type;
         dummy->category = CAT_TEMP;
         dummy->value.temp_no = new_temp();
         return dummy;
    }

    // This check is for the r-value. If it's not numeric, it's an error.
    if (!is_numeric(addr->type)) {
         yyerror("Error: R-value is not of a numeric type");
         Addr* dummy = new_addr();
         dummy->type = dst_type;
         dummy->category = CAT_TEMP;
         dummy->value.temp_no = new_temp();
         return dummy;
    }

    if (addr->type == dst_type) {
        if (addr->category == CAT_TEMP || 
            addr->category == CAT_INTCONST || 
            addr->category == CAT_FLTCONST) 
        {
            Addr* copy = new_addr();
            *copy = *addr;
            return copy;
        }
        else 
        {
            return load_to_temp(addr); 
        }
    }

    // Types do NOT match. We must convert.
    char* dst_type_str = type_to_str(dst_type);
    char* op = get_conversion_op(addr->type, dst_type);
    int dst_temp;

    if (addr->category == CAT_INTCONST) {
        dst_temp = new_temp();
        printf("[%s] t%d = %s%d\n", 
            dst_type_str, dst_temp, op, addr->value.intconst);
    } 
    else if (addr->category == CAT_FLTCONST) {
        dst_temp = new_temp();
        printf("[%s] t%d = %s%.17f\n", 
            dst_type_str, dst_temp, op, addr->value.dblconst);
    }
    else {
        Addr* src_temp = load_to_temp(addr); 
        dst_temp = new_temp();               

        printf("[%s] t%d = %st%d\n",  
            dst_type_str, dst_temp, op, src_temp->value.temp_no);
        free(src_temp);
    }

    Addr* final_addr = new_addr();
    final_addr->type = dst_type;
    final_addr->category = CAT_TEMP;
    final_addr->value.temp_no = dst_temp;
    return final_addr;
}