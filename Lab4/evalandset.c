#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int yyparse(void);
extern FILE *yyin;

#include "y.tab.c"
#include "lex.yy.c"


int STindex(char *str) {
   for (int i = 0; i < nstentry; ++i) {
      if (!strcmp(str, ST[i].id)) return i;
   }
   return -1;
}

char* STload(char* id) {
   int i = STindex(id);
   if (i == -1) {
      fprintf(stderr, "*** Undefined string %s\n", id);
      return strdup(""); 
   }
   return strdup(ST[i].str);
}

void STstore(char* id, char* str) {
   int i = STindex(id);
   if (i == -1) {
      i = nstentry++;
      ST[i].id = strdup(id);
   } else {
      free(ST[i].str);
   }
   ST[i].str = strdup(str);
}

char* repeat_string(char* str, int num) {
    if (num <= 0) return strdup("");
    size_t len = strlen(str);
    char* res = (char*) malloc(len * num + 1);
    res[0] = '\0';
    for (int i = 0; i < num; i++) {
        strcat(res, str);
    }
    return res;
}

char* add_strings(char* str1, char* str2) {
    char* res = (char*) malloc(strlen(str1) + strlen(str2) + 1);
    strcpy(res, str1);
    strcat(res, str2);
    return res;
}

char* sub_strings(char* str1, char* str2) {
    int n1 = strlen(str1);
    int n2 = strlen(str2);
    bool *removed_indices = (bool*)calloc(n1, sizeof(bool));
    
    int s1_idx = 0;
    for (int i = 0; i < n2; ++i) {
        bool found = false;
        for (int j = s1_idx; j < n1; ++j) {
            if (str1[j] == str2[i]) {
                removed_indices[j] = true;
                s1_idx = j + 1;
                found = true;
                break;
            }
        }
        if (!found) break; 
    }

    char* res = (char*)malloc(n1 + 1);
    int k = 0;
    for (int i = 0; i < n1; ++i) {
        if (!removed_indices[i]) {
            res[k++] = str1[i];
        }
    }
    res[k] = '\0';
    free(removed_indices);
    return res;
}

char* index_string(char* str, struct _range* range) {
    int len = strlen(str);
    char* res = NULL;
    int m, n, slice_len;

    switch (range->type) {
        case PREFIX: // [<m]
            m = (range->m < 0) ? 0 : range->m;
            slice_len = (m > len) ? len : m;
            res = (char*)malloc(slice_len + 1);
            strncpy(res, str, slice_len);
            res[slice_len] = '\0';
            break;
        case SUFFIX: // [>m]
            m = (range->m < 0) ? 0 : range->m;
            slice_len = (m > len) ? len : m;
            res = (char*)malloc(slice_len + 1);
            strcpy(res, str + len - slice_len);
            break;
        case SINGLE_INDEX: // [m]
            m = range->m;
            if (m >= 0 && m < len) {
                res = (char*)malloc(2);
                res[0] = str[m];
                res[1] = '\0';
            } else {
                res = strdup("");
            }
            break;
        case SUBSTRING: // [m,n]
            m = range->m;
            n = range->n;
            if (m < 0) m = 0;
            if (n >= len) n = len - 1;

            if (m > n || m >= len) {
                 res = strdup("");
            } else {
                slice_len = n - m + 1;
                res = (char*)malloc(slice_len + 1);
                strncpy(res, str + m, slice_len);
                res[slice_len] = '\0';
            }
            break;
    }
    return res;
}

int main(int argc, char *argv[]) {
   if (argc > 1) {
       yyin = fopen(argv[1], "r");
       if (!yyin) {
           perror(argv[1]);
           return 1;
       }
   }
   yyparse();
   if (yyin) fclose(yyin);
   return 0;
}