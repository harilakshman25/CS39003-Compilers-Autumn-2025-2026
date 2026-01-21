#ifndef ADVCODEGEN_H
#define ADVCODEGEN_H

#define CAT_INTCONST 1
#define CAT_FLTCONST 2
#define CAT_TEMP     3
#define CAT_OFFSET   4  // Static offset from base (e.g., global var)
#define CAT_TOFFSET  5  // Offset stored in a temporary (e.g., array/struct)

typedef enum { BASIC, ARRAY, STRUCTURE } TypeCategory;

typedef struct {
    TypeCategory cat;
    int width;
    int basetype_token; // For BASIC type
    int ref_type_idx;   // For ARRAY, and STRUCTURE (holds ST index) 
    int dimension;      // For ARRAY
    char* name;         // For STRUCTURE tag name 
    int is_definition_complete; // Flag to track struct completion
} TTEntry;

typedef struct {
    char* name;
    int type_idx;
    int offset;
} STEntry;

void init_tt();
int add_array_type_to_tt(int ref_type_idx, int dim);
void print_tt();
void add_symbol_to_st(char* name, int type_idx, int st_idx);
void print_st();
int add_structure_type_to_tt(char* name, int st_idx);
void update_structure_width(int type_idx);
int find_struct_type_by_name(char* name);

extern TTEntry TT[];
extern int g_st_count;

typedef struct {
    int type;       // TT index
    int category;   
    union {
        int intconst;
        double dblconst;
        int temp_no;
    } value;
    int offset;     // For category=CAT_OFFSET
    int st_idx;     // Contextual symbol table index
    char *name;     // For delayed ID lookup
} Addr;

int new_temp();
char* type_to_str(int type_idx);
int is_numeric(int type_idx);
int is_integer(int type_idx);
int get_wider_type(int t1, int t2);
char* get_conversion_op(int src, int dst);
Addr* new_addr();
Addr* find_symbol(char* name, int st_idx);
Addr* load_to_temp(Addr* addr);
Addr* convert_to_temp(Addr* addr, int dst_type);

// Linked list for backpatching
typedef struct List {
    int instr_index;
    struct List* next;
} List;


#define MAX_INSTRUCTIONS 2000
extern char tac_instructions[MAX_INSTRUCTIONS][200];
extern int leader_instructions[MAX_INSTRUCTIONS];
extern int g_next_instr;

List* makelist(int i);
List* merge(List* l1, List* l2);
void backpatch(List* l, int i);
int get_next_instr();
void gen_instr(const char* format, ...);
void set_leader(int i);
void correct_leader_instructions() ;

void get_operand_str(Addr* a, char* buf);
Addr* gen_arithmetic(Addr* left, Addr* right, const char* op, int require_integer);
void gen_comparison(Addr* left, Addr* right, const char* relop, List** truelist, List** falselist);
void gen_store(Addr* lval, Addr* rval);

#endif