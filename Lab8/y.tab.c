/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "advcodegen.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
void yyerror(char *);

#include "advcodegen.h" 


#line 83 "y.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    INTCONST = 258,                /* INTCONST  */
    FLTCONST = 259,                /* FLTCONST  */
    ID = 260,                      /* ID  */
    STRUCT = 261,                  /* STRUCT  */
    LNG = 262,                     /* LNG  */
    INT = 263,                     /* INT  */
    FLT = 264,                     /* FLT  */
    DBL = 265,                     /* DBL  */
    IF = 266,                      /* IF  */
    ELSE = 267,                    /* ELSE  */
    WHILE = 268,                   /* WHILE  */
    RELOP = 269,                   /* RELOP  */
    BOOL_OR = 270,                 /* BOOL_OR  */
    BOOL_AND = 271,                /* BOOL_AND  */
    BOOL_NOT = 272                 /* BOOL_NOT  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define INTCONST 258
#define FLTCONST 259
#define ID 260
#define STRUCT 261
#define LNG 262
#define INT 263
#define FLT 264
#define DBL 265
#define IF 266
#define ELSE 267
#define WHILE 268
#define RELOP 269
#define BOOL_OR 270
#define BOOL_AND 271
#define BOOL_NOT 272

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 13 "advcodegen.y"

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

#line 189 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INTCONST = 3,                   /* INTCONST  */
  YYSYMBOL_FLTCONST = 4,                   /* FLTCONST  */
  YYSYMBOL_ID = 5,                         /* ID  */
  YYSYMBOL_STRUCT = 6,                     /* STRUCT  */
  YYSYMBOL_LNG = 7,                        /* LNG  */
  YYSYMBOL_INT = 8,                        /* INT  */
  YYSYMBOL_FLT = 9,                        /* FLT  */
  YYSYMBOL_DBL = 10,                       /* DBL  */
  YYSYMBOL_IF = 11,                        /* IF  */
  YYSYMBOL_ELSE = 12,                      /* ELSE  */
  YYSYMBOL_WHILE = 13,                     /* WHILE  */
  YYSYMBOL_RELOP = 14,                     /* RELOP  */
  YYSYMBOL_BOOL_OR = 15,                   /* BOOL_OR  */
  YYSYMBOL_BOOL_AND = 16,                  /* BOOL_AND  */
  YYSYMBOL_BOOL_NOT = 17,                  /* BOOL_NOT  */
  YYSYMBOL_18_ = 18,                       /* '='  */
  YYSYMBOL_19_ = 19,                       /* '+'  */
  YYSYMBOL_20_ = 20,                       /* '-'  */
  YYSYMBOL_21_ = 21,                       /* '*'  */
  YYSYMBOL_22_ = 22,                       /* '/'  */
  YYSYMBOL_23_ = 23,                       /* '%'  */
  YYSYMBOL_24_ = 24,                       /* ';'  */
  YYSYMBOL_25_ = 25,                       /* '{'  */
  YYSYMBOL_26_ = 26,                       /* '}'  */
  YYSYMBOL_27_ = 27,                       /* ','  */
  YYSYMBOL_28_ = 28,                       /* '['  */
  YYSYMBOL_29_ = 29,                       /* ']'  */
  YYSYMBOL_30_ = 30,                       /* '('  */
  YYSYMBOL_31_ = 31,                       /* ')'  */
  YYSYMBOL_32_ = 32,                       /* '.'  */
  YYSYMBOL_YYACCEPT = 33,                  /* $accept  */
  YYSYMBOL_PROG = 34,                      /* PROG  */
  YYSYMBOL_PRINT_TABLES = 35,              /* PRINT_TABLES  */
  YYSYMBOL_M_START = 36,                   /* M_START  */
  YYSYMBOL_DECLIST = 37,                   /* DECLIST  */
  YYSYMBOL_N_START = 38,                   /* N_START  */
  YYSYMBOL_DECL = 39,                      /* DECL  */
  YYSYMBOL_M_DECL = 40,                    /* M_DECL  */
  YYSYMBOL_M_STRUCT = 41,                  /* M_STRUCT  */
  YYSYMBOL_M_STRUCT_BEGIN = 42,            /* M_STRUCT_BEGIN  */
  YYSYMBOL_M_STRUCT_END = 43,              /* M_STRUCT_END  */
  YYSYMBOL_VARLIST = 44,                   /* VARLIST  */
  YYSYMBOL_N_DECL = 45,                    /* N_DECL  */
  YYSYMBOL_VAR = 46,                       /* VAR  */
  YYSYMBOL_PROPGATE_TYPE_1 = 47,           /* PROPGATE_TYPE_1  */
  YYSYMBOL_DIM = 48,                       /* DIM  */
  YYSYMBOL_PROPGATE_TYPE_2 = 49,           /* PROPGATE_TYPE_2  */
  YYSYMBOL_BASIC = 50,                     /* BASIC  */
  YYSYMBOL_M_ST_IDX_GLOBAL = 51,           /* M_ST_IDX_GLOBAL  */
  YYSYMBOL_M_ST_IDX_MEMBER = 52,           /* M_ST_IDX_MEMBER  */
  YYSYMBOL_M = 53,                         /* M  */
  YYSYMBOL_N = 54,                         /* N  */
  YYSYMBOL_STMTLIST = 55,                  /* STMTLIST  */
  YYSYMBOL_STMT = 56,                      /* STMT  */
  YYSYMBOL_IF_STMT = 57,                   /* IF_STMT  */
  YYSYMBOL_IF_ELSE_STMT = 58,              /* IF_ELSE_STMT  */
  YYSYMBOL_WHILE_STMT = 59,                /* WHILE_STMT  */
  YYSYMBOL_BOOL = 60,                      /* BOOL  */
  YYSYMBOL_ASGN = 61,                      /* ASGN  */
  YYSYMBOL_EXPR = 62,                      /* EXPR  */
  YYSYMBOL_TERM = 63,                      /* TERM  */
  YYSYMBOL_FACTOR = 64,                    /* FACTOR  */
  YYSYMBOL_ITEM = 65,                      /* ITEM  */
  YYSYMBOL_SMPLITEM = 66,                  /* SMPLITEM  */
  YYSYMBOL_AREF = 67                       /* AREF  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   118

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  33
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  35
/* YYNRULES -- Number of rules.  */
#define YYNRULES  63
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  122

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   272


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,    23,     2,     2,
      30,    31,    21,    19,    27,    20,    32,    22,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    24,
       2,    18,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    28,     2,    29,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    25,     2,    26,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    64,    64,    71,    80,    87,    88,    92,    96,    97,
      98,    99,   103,   107,   120,   129,   137,   138,   142,   146,
     154,   158,   165,   169,   173,   174,   175,   176,   183,   187,
     198,   201,   209,   214,   218,   219,   220,   221,   225,   233,
     243,   254,   260,   266,   271,   273,   281,   288,   292,   296,
     300,   304,   308,   312,   316,   323,   330,   331,   335,   355,
     418,   423,   430,   468
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INTCONST", "FLTCONST",
  "ID", "STRUCT", "LNG", "INT", "FLT", "DBL", "IF", "ELSE", "WHILE",
  "RELOP", "BOOL_OR", "BOOL_AND", "BOOL_NOT", "'='", "'+'", "'-'", "'*'",
  "'/'", "'%'", "';'", "'{'", "'}'", "','", "'['", "']'", "'('", "')'",
  "'.'", "$accept", "PROG", "PRINT_TABLES", "M_START", "DECLIST",
  "N_START", "DECL", "M_DECL", "M_STRUCT", "M_STRUCT_BEGIN",
  "M_STRUCT_END", "VARLIST", "N_DECL", "VAR", "PROPGATE_TYPE_1", "DIM",
  "PROPGATE_TYPE_2", "BASIC", "M_ST_IDX_GLOBAL", "M_ST_IDX_MEMBER", "M",
  "N", "STMTLIST", "STMT", "IF_STMT", "IF_ELSE_STMT", "WHILE_STMT", "BOOL",
  "ASGN", "EXPR", "TERM", "FACTOR", "ITEM", "SMPLITEM", "AREF", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-56)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-32)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -56,     4,    80,   -56,     8,   -56,   -56,   -56,   -56,    49,
     -56,   -56,    -4,   -56,    80,    19,   -56,    19,    59,   -56,
     -56,    -2,   -56,    80,    24,    39,    42,   -56,   -56,    55,
     -56,    53,   -56,    79,   -56,   -56,   -56,   -56,   -56,    29,
      94,   -56,    19,   -56,     6,    68,    71,   -56,    72,     3,
     -56,    73,   -56,     7,   -56,   -56,     6,     6,    -1,    54,
      70,   -56,    69,     6,     3,     3,     3,    58,    79,   -56,
     -56,    48,   -56,    11,    15,   -56,   -56,   -56,     3,     3,
       3,     3,     3,     3,    22,    36,    38,    -3,   -56,   -56,
      42,   -56,   -56,   -56,     6,     6,    78,    44,    70,    70,
     -56,   -56,   -56,   -56,   -56,   -56,   -56,    88,   -56,   -56,
      81,    82,   -56,    93,    83,    95,   -56,   -56,    85,   -56,
      86,   -56
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       4,     0,     0,     1,     0,    25,    24,    26,    27,     7,
       6,    12,    13,    33,     0,     0,    14,     0,    30,     5,
      20,     0,    16,     0,     0,    28,    22,     8,    18,     7,
       9,     0,    30,     0,    32,    35,    36,    37,    34,     0,
       0,    19,     0,    15,    28,     0,    60,    58,    61,    28,
      29,     0,    17,     0,    54,    55,    28,    28,     0,     0,
      49,    53,    56,    28,    28,    28,    28,     0,     0,    23,
      11,     0,    43,     0,     0,    30,    30,    30,    28,    28,
      28,    28,    28,    28,     0,     0,     0,     0,    46,    59,
      22,    10,    44,    57,    28,    28,     0,    45,    47,    48,
      50,    51,    52,    30,    63,    62,    21,    41,    42,    33,
       0,    30,    33,    38,    30,     0,    40,    30,     0,    33,
      30,    39
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -56,   -56,   -56,   -56,    90,   -56,    97,   -56,   -56,   -56,
     -56,   -12,   -56,    74,   -56,    25,   -56,   -56,   -56,   -56,
     -32,   -56,   -43,   -56,   -56,   -56,   -56,   -55,   -56,   -46,
       0,    13,    89,    50,   -56
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,    13,     2,     9,    14,    10,    15,    17,    23,
      53,    21,    42,    22,    26,    41,    90,    11,    33,    68,
      25,   115,    18,    34,    35,    36,    37,    58,    38,    59,
      60,    61,    62,    47,    48
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      45,    72,    73,    67,     3,    24,    54,    55,    84,    54,
      55,    74,    20,    12,    75,    76,    79,    80,    85,    86,
      87,    16,    27,    56,    20,    28,    75,    76,    93,    78,
      77,    70,    97,    66,    79,    80,    57,    75,    76,   107,
     108,    71,    92,    94,    95,    96,    93,    49,    30,    -3,
      31,    28,    32,   103,    -3,    79,    80,    79,    80,    -2,
      -3,    50,    -3,    79,    80,   104,   111,   105,    78,   114,
      40,   110,    91,    79,    80,    28,   120,    79,    80,    98,
      99,    43,    88,    44,    46,   118,     4,     5,     6,     7,
       8,    81,    82,    83,   100,   101,   102,    51,    63,    64,
      65,    50,    69,   109,    76,   -31,   112,   117,   113,   116,
     119,    19,   121,    29,    39,   106,    52,     0,    89
};

static const yytype_int8 yycheck[] =
{
      32,    56,    57,    49,     0,    17,     3,     4,    63,     3,
       4,    57,     5,     5,    15,    16,    19,    20,    64,    65,
      66,    25,    24,    17,     5,    27,    15,    16,    31,    14,
      31,    24,    78,    30,    19,    20,    30,    15,    16,    94,
      95,    53,    31,    75,    76,    77,    31,    18,    24,     0,
      11,    27,    13,    31,     5,    19,    20,    19,    20,     0,
      11,    32,    13,    19,    20,    29,   109,    29,    14,   112,
      28,   103,    24,    19,    20,    27,   119,    19,    20,    79,
      80,    26,    24,    30,     5,   117,     6,     7,     8,     9,
      10,    21,    22,    23,    81,    82,    83,     3,    30,    28,
      28,    32,    29,    25,    16,    12,    25,    12,    26,    26,
      25,    14,    26,    23,    25,    90,    42,    -1,    68
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    34,    36,     0,     6,     7,     8,     9,    10,    37,
      39,    50,     5,    35,    38,    40,    25,    41,    55,    39,
       5,    44,    46,    42,    44,    53,    47,    24,    27,    37,
      24,    11,    13,    51,    56,    57,    58,    59,    61,    65,
      28,    48,    45,    26,    30,    53,     5,    66,    67,    18,
      32,     3,    46,    43,     3,     4,    17,    30,    60,    62,
      63,    64,    65,    30,    28,    28,    30,    62,    52,    29,
      24,    44,    60,    60,    62,    15,    16,    31,    14,    19,
      20,    21,    22,    23,    60,    62,    62,    62,    24,    66,
      49,    24,    31,    31,    53,    53,    53,    62,    63,    63,
      64,    64,    64,    31,    29,    29,    48,    60,    60,    25,
      53,    55,    25,    26,    55,    54,    26,    12,    53,    25,
      55,    26
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    33,    34,    35,    36,    37,    37,    38,    39,    39,
      39,    39,    40,    41,    42,    43,    44,    44,    45,    46,
      47,    48,    48,    49,    50,    50,    50,    50,    51,    52,
      53,    54,    55,    55,    56,    56,    56,    56,    57,    58,
      59,    60,    60,    60,    60,    60,    61,    62,    62,    62,
      63,    63,    63,    63,    64,    64,    64,    64,    65,    65,
      66,    66,    67,    67
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     4,     0,     0,     3,     1,     0,     4,     5,
       9,     8,     0,     0,     0,     0,     1,     4,     0,     3,
       0,     5,     0,     0,     1,     1,     1,     1,     0,     0,
       0,     0,     3,     0,     1,     1,     1,     1,     8,    14,
       9,     4,     4,     2,     3,     3,     4,     3,     3,     1,
       3,     3,     3,     1,     1,     1,     1,     3,     2,     4,
       1,     1,     4,     4
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* PROG: M_START DECLIST PRINT_TABLES STMTLIST  */
#line 65 "advcodegen.y"
      { 
          backpatch((yyvsp[0].stmt).nextlist, get_next_instr()); 
      }
#line 1315 "y.tab.c"
    break;

  case 3: /* PRINT_TABLES: %empty  */
#line 71 "advcodegen.y"
      {
          printf("\n+++ All declarations read\n\n");
          print_tt();
          print_st();
      }
#line 1325 "y.tab.c"
    break;

  case 4: /* M_START: %empty  */
#line 80 "advcodegen.y"
      { 
        (yyval.type).st_idx = 0;
        (yyval.type).type_idx = -1; 
      }
#line 1334 "y.tab.c"
    break;

  case 7: /* N_START: %empty  */
#line 92 "advcodegen.y"
      { (yyval.type)=(yyvsp[(-1) - (0)].type);  }
#line 1340 "y.tab.c"
    break;

  case 12: /* M_DECL: %empty  */
#line 103 "advcodegen.y"
      { (yyval.type)= (yyvsp[0].type); }
#line 1346 "y.tab.c"
    break;

  case 13: /* M_STRUCT: %empty  */
#line 107 "advcodegen.y"
      {
          int type_idx = find_struct_type_by_name((yyvsp[0].str));
          if (type_idx < 0) {
              char msg[100];
              sprintf(msg, "Undeclared struct type '%s'", (yyvsp[0].str));
              yyerror(msg);
          }
          (yyval.type).type_idx=type_idx;
          (yyval.type).st_idx=(yyvsp[(-2) - (0)].type).st_idx;
      }
#line 1361 "y.tab.c"
    break;

  case 14: /* M_STRUCT_BEGIN: %empty  */
#line 120 "advcodegen.y"
      {
        int new_st_idx = g_st_count++;
        int type_idx = add_structure_type_to_tt((yyvsp[(-1) - (0)].str),new_st_idx);
        (yyval.type).st_idx=new_st_idx;
        (yyval.type).type_idx=type_idx;
    }
#line 1372 "y.tab.c"
    break;

  case 15: /* M_STRUCT_END: %empty  */
#line 129 "advcodegen.y"
      {
        (yyval.type).type_idx=(yyvsp[(-2) - (0)].type).type_idx;
        (yyval.type).st_idx=(yyvsp[(-6) - (0)].type).st_idx;
        update_structure_width((yyval.type).type_idx);
    }
#line 1382 "y.tab.c"
    break;

  case 18: /* N_DECL: %empty  */
#line 142 "advcodegen.y"
      { (yyval.type) = (yyvsp[(-2) - (0)].type); }
#line 1388 "y.tab.c"
    break;

  case 19: /* VAR: ID PROPGATE_TYPE_1 DIM  */
#line 147 "advcodegen.y"
      {
          (yyval.type) = (yyvsp[0].type);
          add_symbol_to_st((yyvsp[-2].str), (yyval.type).type_idx,(yyval.type).st_idx);
      }
#line 1397 "y.tab.c"
    break;

  case 20: /* PROPGATE_TYPE_1: %empty  */
#line 154 "advcodegen.y"
      { (yyval.type) = (yyvsp[(-1) - (0)].type); }
#line 1403 "y.tab.c"
    break;

  case 21: /* DIM: '[' INTCONST ']' PROPGATE_TYPE_2 DIM  */
#line 159 "advcodegen.y"
      {
          int inner = (yyvsp[0].type).type_idx;
          int d = (yyvsp[-3].intconst);
          (yyval.type).type_idx = add_array_type_to_tt(inner, d);
          (yyval.type).st_idx=(yyvsp[-5].type).st_idx;
      }
#line 1414 "y.tab.c"
    break;

  case 22: /* DIM: %empty  */
#line 165 "advcodegen.y"
      { (yyval.type) = (yyvsp[0].type); }
#line 1420 "y.tab.c"
    break;

  case 23: /* PROPGATE_TYPE_2: %empty  */
#line 169 "advcodegen.y"
      { (yyval.type) = (yyvsp[(-3) - (0)].type); }
#line 1426 "y.tab.c"
    break;

  case 24: /* BASIC: INT  */
#line 173 "advcodegen.y"
            { (yyval.type).type_idx = 0; (yyval.type).st_idx = (yyvsp[-1].type).st_idx; }
#line 1432 "y.tab.c"
    break;

  case 25: /* BASIC: LNG  */
#line 174 "advcodegen.y"
            { (yyval.type).type_idx = 1; (yyval.type).st_idx = (yyvsp[-1].type).st_idx; }
#line 1438 "y.tab.c"
    break;

  case 26: /* BASIC: FLT  */
#line 175 "advcodegen.y"
            { (yyval.type).type_idx = 2; (yyval.type).st_idx = (yyvsp[-1].type).st_idx; }
#line 1444 "y.tab.c"
    break;

  case 27: /* BASIC: DBL  */
#line 176 "advcodegen.y"
            { (yyval.type).type_idx = 3; (yyval.type).st_idx = (yyvsp[-1].type).st_idx; }
#line 1450 "y.tab.c"
    break;

  case 28: /* M_ST_IDX_GLOBAL: %empty  */
#line 183 "advcodegen.y"
      { (yyval.type).st_idx = 0; }
#line 1456 "y.tab.c"
    break;

  case 29: /* M_ST_IDX_MEMBER: %empty  */
#line 187 "advcodegen.y"
      {
        int base_type_idx = (yyvsp[(-1) - (0)].addr)->type;
        if (base_type_idx < 0 || TT[base_type_idx].cat != STRUCTURE) {
            yyerror("Request for member in non-structure type");
            (yyval.type).st_idx = -1;
        } else {
            (yyval.type).st_idx = TT[base_type_idx].ref_type_idx;
        }
    }
#line 1470 "y.tab.c"
    break;

  case 30: /* M: %empty  */
#line 198 "advcodegen.y"
      { (yyval.instr) = get_next_instr(); }
#line 1476 "y.tab.c"
    break;

  case 31: /* N: %empty  */
#line 201 "advcodegen.y"
      {
        (yyval.stmt).nextlist = makelist(get_next_instr());
        gen_instr("       goto"); 
        set_leader(get_next_instr());
    }
#line 1486 "y.tab.c"
    break;

  case 32: /* STMTLIST: STMTLIST M STMT  */
#line 210 "advcodegen.y"
      { 
          backpatch((yyvsp[-2].stmt).nextlist, (yyvsp[-1].instr));
          (yyval.stmt).nextlist = (yyvsp[0].stmt).nextlist;
      }
#line 1495 "y.tab.c"
    break;

  case 33: /* STMTLIST: %empty  */
#line 214 "advcodegen.y"
                  { (yyval.stmt).nextlist = NULL; }
#line 1501 "y.tab.c"
    break;

  case 34: /* STMT: ASGN  */
#line 218 "advcodegen.y"
           { (yyval.stmt).nextlist = NULL; }
#line 1507 "y.tab.c"
    break;

  case 35: /* STMT: IF_STMT  */
#line 219 "advcodegen.y"
              { (yyval.stmt).nextlist = (yyvsp[0].stmt).nextlist; }
#line 1513 "y.tab.c"
    break;

  case 36: /* STMT: IF_ELSE_STMT  */
#line 220 "advcodegen.y"
                   { (yyval.stmt).nextlist = (yyvsp[0].stmt).nextlist; }
#line 1519 "y.tab.c"
    break;

  case 37: /* STMT: WHILE_STMT  */
#line 221 "advcodegen.y"
                 { (yyval.stmt).nextlist = (yyvsp[0].stmt).nextlist; }
#line 1525 "y.tab.c"
    break;

  case 38: /* IF_STMT: IF '(' BOOL ')' M '{' STMTLIST '}'  */
#line 226 "advcodegen.y"
      {
          backpatch((yyvsp[-5].bool).truelist, (yyvsp[-3].instr));
          (yyval.stmt).nextlist = merge((yyvsp[-5].bool).falselist, (yyvsp[-1].stmt).nextlist);
      }
#line 1534 "y.tab.c"
    break;

  case 39: /* IF_ELSE_STMT: IF '(' BOOL ')' M '{' STMTLIST '}' N ELSE M '{' STMTLIST '}'  */
#line 234 "advcodegen.y"
      {
          backpatch((yyvsp[-11].bool).truelist, (yyvsp[-9].instr));
          backpatch((yyvsp[-11].bool).falselist, (yyvsp[-3].instr));
          (yyval.stmt).nextlist = merge((yyvsp[-7].stmt).nextlist, (yyvsp[-5].stmt).nextlist);
          (yyval.stmt).nextlist = merge((yyval.stmt).nextlist, (yyvsp[-1].stmt).nextlist);
      }
#line 1545 "y.tab.c"
    break;

  case 40: /* WHILE_STMT: WHILE M '(' BOOL ')' M '{' STMTLIST '}'  */
#line 244 "advcodegen.y"
      {
          backpatch((yyvsp[-1].stmt).nextlist, (yyvsp[-7].instr));
          backpatch((yyvsp[-5].bool).truelist, (yyvsp[-3].instr));
          (yyval.stmt).nextlist = (yyvsp[-5].bool).falselist;
          gen_instr("       goto %d", (yyvsp[-7].instr));
          set_leader(get_next_instr());
      }
#line 1557 "y.tab.c"
    break;

  case 41: /* BOOL: BOOL BOOL_OR M BOOL  */
#line 255 "advcodegen.y"
      {
          backpatch((yyvsp[-3].bool).falselist, (yyvsp[-1].instr));
          (yyval.bool).truelist = merge((yyvsp[-3].bool).truelist, (yyvsp[0].bool).truelist);
          (yyval.bool).falselist = (yyvsp[0].bool).falselist;
      }
#line 1567 "y.tab.c"
    break;

  case 42: /* BOOL: BOOL BOOL_AND M BOOL  */
#line 261 "advcodegen.y"
      {
          backpatch((yyvsp[-3].bool).truelist, (yyvsp[-1].instr));
          (yyval.bool).truelist = (yyvsp[0].bool).truelist;
          (yyval.bool).falselist = merge((yyvsp[-3].bool).falselist, (yyvsp[0].bool).falselist);
      }
#line 1577 "y.tab.c"
    break;

  case 43: /* BOOL: BOOL_NOT BOOL  */
#line 267 "advcodegen.y"
      {
          (yyval.bool).truelist = (yyvsp[0].bool).falselist;
          (yyval.bool).falselist = (yyvsp[0].bool).truelist;
      }
#line 1586 "y.tab.c"
    break;

  case 44: /* BOOL: '(' BOOL ')'  */
#line 272 "advcodegen.y"
      { (yyval.bool) = (yyvsp[-1].bool); }
#line 1592 "y.tab.c"
    break;

  case 45: /* BOOL: EXPR RELOP EXPR  */
#line 274 "advcodegen.y"
      {
          gen_comparison((yyvsp[-2].addr), (yyvsp[0].addr), (yyvsp[-1].str), &(yyval.bool).truelist, &(yyval.bool).falselist);
          free((yyvsp[-1].str)); 
      }
#line 1601 "y.tab.c"
    break;

  case 46: /* ASGN: ITEM '=' EXPR ';'  */
#line 282 "advcodegen.y"
    {
        gen_store((yyvsp[-3].addr), (yyvsp[-1].addr));
    }
#line 1609 "y.tab.c"
    break;

  case 47: /* EXPR: EXPR '+' TERM  */
#line 289 "advcodegen.y"
    {
        (yyval.addr) = gen_arithmetic((yyvsp[-2].addr), (yyvsp[0].addr), "+", 0); // 0 = not integer only
    }
#line 1617 "y.tab.c"
    break;

  case 48: /* EXPR: EXPR '-' TERM  */
#line 293 "advcodegen.y"
    {
        (yyval.addr) = gen_arithmetic((yyvsp[-2].addr), (yyvsp[0].addr), "-", 0);
    }
#line 1625 "y.tab.c"
    break;

  case 49: /* EXPR: TERM  */
#line 296 "advcodegen.y"
           { (yyval.addr) = (yyvsp[0].addr); }
#line 1631 "y.tab.c"
    break;

  case 50: /* TERM: TERM '*' FACTOR  */
#line 301 "advcodegen.y"
    {
        (yyval.addr) = gen_arithmetic((yyvsp[-2].addr), (yyvsp[0].addr), "*", 0);
    }
#line 1639 "y.tab.c"
    break;

  case 51: /* TERM: TERM '/' FACTOR  */
#line 305 "advcodegen.y"
    {
        (yyval.addr) = gen_arithmetic((yyvsp[-2].addr), (yyvsp[0].addr), "/", 0);
    }
#line 1647 "y.tab.c"
    break;

  case 52: /* TERM: TERM '%' FACTOR  */
#line 309 "advcodegen.y"
    {
        (yyval.addr) = gen_arithmetic((yyvsp[-2].addr), (yyvsp[0].addr), "%", 1); // 1 = integer only
    }
#line 1655 "y.tab.c"
    break;

  case 53: /* TERM: FACTOR  */
#line 312 "advcodegen.y"
             { (yyval.addr) = (yyvsp[0].addr); }
#line 1661 "y.tab.c"
    break;

  case 54: /* FACTOR: INTCONST  */
#line 317 "advcodegen.y"
    {
        (yyval.addr) = new_addr();
        (yyval.addr)->type = 0; // INT
        (yyval.addr)->category = CAT_INTCONST;
        (yyval.addr)->value.intconst = (yyvsp[0].intconst);
    }
#line 1672 "y.tab.c"
    break;

  case 55: /* FACTOR: FLTCONST  */
#line 324 "advcodegen.y"
    {
        (yyval.addr) = new_addr();
        (yyval.addr)->type = 3; // DBL
        (yyval.addr)->category = CAT_FLTCONST;
        (yyval.addr)->value.dblconst = (yyvsp[0].fltconst);
    }
#line 1683 "y.tab.c"
    break;

  case 56: /* FACTOR: ITEM  */
#line 330 "advcodegen.y"
           { (yyval.addr) = (yyvsp[0].addr); }
#line 1689 "y.tab.c"
    break;

  case 57: /* FACTOR: '(' EXPR ')'  */
#line 331 "advcodegen.y"
                   { (yyval.addr) = (yyvsp[-1].addr); }
#line 1695 "y.tab.c"
    break;

  case 58: /* ITEM: M_ST_IDX_GLOBAL SMPLITEM  */
#line 336 "advcodegen.y"
    {
        (yyval.addr) = (yyvsp[0].addr);
        int st_idx = (yyvsp[-1].type).st_idx;
        (yyval.addr)->st_idx = st_idx;

        if ((yyval.addr)->name) { // It was a simple ID, resolve it now
            Addr* sym = find_symbol((yyval.addr)->name, st_idx);
            free((yyval.addr)->name); (yyval.addr)->name = NULL;
            if (!sym) {
                yyerror("Undeclared variable");
                (yyval.addr)->type = -1;
            } else {
                (yyval.addr)->type = sym->type;
                (yyval.addr)->category = CAT_OFFSET;
                (yyval.addr)->offset = sym->offset;
                free(sym);
            }
        }
    }
#line 1719 "y.tab.c"
    break;

  case 59: /* ITEM: ITEM '.' M_ST_IDX_MEMBER SMPLITEM  */
#line 356 "advcodegen.y"
    {
        Addr* base = (yyvsp[-3].addr);
        Addr* field = (yyvsp[0].addr);
        int st_idx = (yyvsp[-1].type).st_idx;
        field->st_idx = st_idx;
        
        if (st_idx < 0) { 
            (yyval.addr) = new_addr(); (yyval.addr)->type = -1;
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
                (yyval.addr) = new_addr(); (yyval.addr)->type = -1;
                free(base); free(field);
            } else {
                int t_final_addr = new_temp();
                (yyval.addr) = new_addr();
                (yyval.addr)->type = field->type;
                (yyval.addr)->category = CAT_TOFFSET;
                (yyval.addr)->value.temp_no = t_final_addr;
                (yyval.addr)->st_idx = st_idx;
                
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
#line 1783 "y.tab.c"
    break;

  case 60: /* SMPLITEM: ID  */
#line 419 "advcodegen.y"
    {
        (yyval.addr) = new_addr();
        (yyval.addr)->name = (yyvsp[0].str);
    }
#line 1792 "y.tab.c"
    break;

  case 61: /* SMPLITEM: AREF  */
#line 424 "advcodegen.y"
    {
        (yyval.addr) = (yyvsp[0].addr); 
    }
#line 1800 "y.tab.c"
    break;

  case 62: /* AREF: AREF '[' EXPR ']'  */
#line 431 "advcodegen.y"
    {
        Addr* base = (yyvsp[-3].addr);
        Addr* index = (yyvsp[-1].addr);

        if (base->type < 0 || TT[base->type].cat != ARRAY) {
            yyerror("Subscripted value is not an array");
            (yyval.addr) = new_addr(); (yyval.addr)->type = -1;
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
            
            (yyval.addr) = new_addr();
            (yyval.addr)->type = elem_type_idx;
            (yyval.addr)->category = CAT_TOFFSET;
            (yyval.addr)->value.temp_no = t_final;

            free(base);
            free(index);
            if (index_final != index) free(index_final);
        }
    }
#line 1842 "y.tab.c"
    break;

  case 63: /* AREF: ID '[' EXPR ']'  */
#line 469 "advcodegen.y"
    {
        char* id_name = (yyvsp[-3].str); 
        int st_idx = (yyvsp[-4].type).st_idx; 
        Addr* index = (yyvsp[-1].addr);
        
        Addr* sym = find_symbol(id_name, st_idx);
        
        if (!sym) {
            char msg[100];
            sprintf(msg, "Undeclared array variable '%s'", id_name);
            yyerror(msg);
            (yyval.addr) = new_addr(); (yyval.addr)->type = -1;
            free(index);
        } else if (TT[sym->type].cat != ARRAY) {
            yyerror("Subscripted value is not an array");
            (yyval.addr) = new_addr(); (yyval.addr)->type = -1;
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
            
            (yyval.addr) = new_addr();
            (yyval.addr)->type = elem_type_idx;
            (yyval.addr)->category = CAT_TOFFSET;
            (yyval.addr)->value.temp_no = t_final;

            free(sym);
            free(index); 
            if (index_final != index) free(index_final);
        }
        free(id_name);
    }
#line 1891 "y.tab.c"
    break;


#line 1895 "y.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 516 "advcodegen.y"


void yyerror(char *msg) {
    fprintf(stderr, "*** Error: %s\n", msg);
    exit(1);
}
