
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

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

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.4.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 1 "sintatico.y"

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <math.h>

    /* Tipos de nós da AST */
    typedef enum {
        NODE_REAL, NODE_TXT,
        NODE_SOMA, NODE_SUB, NODE_MULT, NODE_DIV, NODE_POT, NODE_RAIZ, NODE_NEG,
        NODE_MAIOR, NODE_MENOR, NODE_MAIORQ, NODE_MENORQ, NODE_IGUAL, NODE_DIF,
        NODE_VAR, NODE_ATRIB, NODE_ATRIB_STR, NODE_VALOR_VAR, NODE_LEIA,
        NODE_PRINT_TXT, NODE_PRINT_EXP, NODE_IMPRIMIR, NODE_IMPRIMIR_CALC,
        NODE_IF, NODE_WHILE, NODE_BLOCO, NODE_OR, NODE_AND, NODE_NOT,
        NODE_DECL_VET, NODE_ATRIB_VET, NODE_VALOR_VET, NODE_LEIA_VET
    } NodeType;

    /* Estrutura base da AST */
    typedef struct ast {
        int nodetype;
        struct ast *left;
        struct ast *right;
    } Ast;

    /* Estruturas específicas dos nós */
    typedef struct {
        int nodetype;
        float number;
    } ValorReal;

    typedef struct {
        int nodetype;
        char texto[256];
    } TextoNode;

    typedef struct {
        int nodetype;
        char var[50];
        int tipo; /* 1 = int, 2 = float */
    } NomeVariavel;

    typedef struct {
        int nodetype;
        char s[50];
        Ast *v;
        char txt[256];
    } Atrib;

    typedef struct {
        int nodetype;
        Ast *cond;
        Ast *tl;
        Ast *el;
    } Flow;

    /* Tabela de Símbolos com suporte a tipos */
    typedef struct {
        char nome[50];
        float valor;
        char str_val[256]; /* armazena o valor se tipo == 3 */
        int tipo; /* 1 = int, 2 = float */
        int eh_vetor;
        int tamanho;
        float * vet_val;
    } Simbolo;

    typedef struct {
        int nodetype;
        char nome[50];
        int tipo_vet;
        int tamanho;
        Ast *indice;
        Ast *valor;
    } VetorNode;

    Simbolo tabela[100];
    int total_simbolos = 0;

    void inserir_simbolo(char *nome, int tipo) {
        for (int i = 0; i < total_simbolos; i++) {
            if (strcmp(tabela[i].nome, nome) == 0) {
                printf("Aviso Semantico: Variavel '%s' ja declarada.\n", nome);
                return;
            }
        }
        strcpy(tabela[total_simbolos].nome, nome);
        tabela[total_simbolos].valor = 0.0;
        tabela[total_simbolos].eh_vetor = 0;
        tabela[total_simbolos].tipo = tipo;
        total_simbolos++;
    }

    int buscar_simbolo(char *nome) {
        for (int i = 0; i < total_simbolos; i++) {
            if (strcmp(tabela[i].nome, nome) == 0)
                return i;
        }
        return -1; /* Retorna -1 se não foi declarada */
    }

    /* Funções construtoras da AST */
    Ast *newast(int nodetype, Ast *l, Ast *r) {
        Ast *n = (Ast*)malloc(sizeof(Ast));
        n->nodetype = nodetype;
        n->left = l;
        n->right = r;
        return n;
    }

    Ast *newvalor(float d) {
        ValorReal *n = (ValorReal*)malloc(sizeof(ValorReal));
        n->nodetype = NODE_REAL;
        n->number = d;
        return (Ast*)n;
    }

    Ast *newtxt(char *str) {
        TextoNode *n = (TextoNode*)malloc(sizeof(TextoNode));
        n->nodetype = NODE_TXT;
        strcpy(n->texto, str);
        return (Ast*)n;
    }

    Ast *newvari(int nodetype, char *nome, int tipo) {
        NomeVariavel *n = (NomeVariavel*)malloc(sizeof(NomeVariavel));
        n->nodetype = nodetype;
        strcpy(n->var, nome);
        n->tipo = tipo;
        return (Ast*)n;
    }

    /* Propaga o tipo (int/float) para declarações múltiplas como: int a, b, c */
    void definir_tipo(Ast *no, int tipo) {
        if (!no) return;
        if (no->nodetype == NODE_VAR) {
            ((NomeVariavel*)no)->tipo = tipo;
        } else if (no->nodetype == NODE_BLOCO) {
            definir_tipo(no->left, tipo);
            definir_tipo(no->right, tipo);
        }
    }

    Ast *newatrib(char *s, Ast *v) {
        Atrib *n = (Atrib*)malloc(sizeof(Atrib));
        n->nodetype = NODE_ATRIB;
        strcpy(n->s, s);
        n->v = v;
        return (Ast*)n;
    }

    Ast *newatrib_str(char *s, char *txt) {
        Atrib *n = (Atrib*)malloc(sizeof(Atrib));
        n->nodetype = NODE_ATRIB_STR;
        strcpy(n->s, s);
        n->v = NULL;
        strcpy(n->txt, txt);
        return (Ast*)n;
    }

    Ast *newflow(int nodetype, Ast *cond, Ast *tl, Ast *el) {
        Flow *n = (Flow*)malloc(sizeof(Flow));
        n->nodetype = nodetype;
        n->cond = cond;
        n->tl = tl;
        n->el = el;
        return (Ast*)n;
    }

    Ast *newcmp(int op, Ast *l, Ast *r) {
        int tipo_no = NODE_IGUAL;
        switch (op) {
            case 1: tipo_no = NODE_MAIOR; break;
            case 2: tipo_no = NODE_MENOR; break;
            case 3: tipo_no = NODE_MAIORQ; break;
            case 4: tipo_no = NODE_MENORQ; break;
            case 5: tipo_no = NODE_IGUAL; break;
            case 6: tipo_no = NODE_DIF; break;
        }
        return newast(tipo_no, l, r);
    }

    Ast *newvetor(int nodetype, char *nome, int tipo_vet, int tamanho, Ast *indice, Ast *valor) {
    VetorNode *n = (VetorNode*)malloc(sizeof(VetorNode));
    n->nodetype = nodetype;
    strcpy(n->nome, nome);
    n->tipo_vet = tipo_vet;
    n->tamanho = tamanho;
    n->indice = indice;
    n->valor = valor;
    return (Ast*)n;
    }

    int yylex();
    void yyerror(char *s) {
        printf("Erro Sintatico: %s\n", s);
    }

    /* Avaliador da AST (Execução e Análise Semântica) */
    float eval(Ast *a) {
        float v = 0;
        int pos;
        if (!a) return 0;

        switch (a->nodetype) {
            case NODE_REAL:
                return ((ValorReal*)a)->number;

            case NODE_TXT:
                printf("%s", ((TextoNode*)a)->texto);
                return 0;

            case NODE_SOMA:
                return eval(a->left) + eval(a->right);

            case NODE_SUB:
                return eval(a->left) - eval(a->right);

            case NODE_MULT:
                return eval(a->left) * eval(a->right);

            case NODE_DIV: {
                float divisor = eval(a->right);
                if (divisor == 0) {
                    printf("Erro Semantico: Divisao por zero!\n");
                    return 0;
                }
                return eval(a->left) / divisor;
            }

            case NODE_POT:
                return pow(eval(a->left), eval(a->right));

            case NODE_RAIZ: {
                float val = eval(a->left);
                if (val < 0) {
                    printf("Erro Semantico: Raiz quadrada de numero negativo!\n");
                    return 0;
                }
                return sqrt(val);
            }

            case NODE_NEG:
                return -eval(a->left);

            case NODE_MAIOR:  return (eval(a->left) >  eval(a->right)) ? 1 : 0;
            case NODE_MENOR:  return (eval(a->left) <  eval(a->right)) ? 1 : 0;
            case NODE_MAIORQ: return (eval(a->left) >= eval(a->right)) ? 1 : 0;
            case NODE_MENORQ: return (eval(a->left) <= eval(a->right)) ? 1 : 0;
            case NODE_IGUAL:  return (eval(a->left) == eval(a->right)) ? 1 : 0;
            case NODE_DIF:    return (eval(a->left) != eval(a->right)) ? 1 : 0;

            case NODE_VAR:
                inserir_simbolo(((NomeVariavel*)a)->var, ((NomeVariavel*)a)->tipo);
                return 0;

            case NODE_ATRIB:
                v = eval(((Atrib*)a)->v);
                pos = buscar_simbolo(((Atrib*)a)->s);
                if (pos == -1) {
                    printf("Erro Semantico: Variavel '%s' nao declarada!\n", ((Atrib*)a)->s);
                } else if (tabela[pos].tipo == 3) {
                    printf("Erro Semantico: Nao e possivel atribuir numero a string '%s'!\n", ((Atrib*)a)->s);
                } else if(tabela[pos].eh_vetor){
                    printf("Erro Semantico: %s e um vetor exige um indice.\n", ((Atrib*)a)->s);
                } else {
                    tabela[pos].valor = (tabela[pos].tipo == 1) ? (int)v : v;
                }
                return v;

            case NODE_ATRIB_STR:
                pos = buscar_simbolo(((Atrib*)a)->s);
                if (pos == -1) {
                    printf("Erro Semantico: Variavel '%s' nao declarada!\n", ((Atrib*)a)->s);
                } else if (tabela[pos].tipo != 3) {
                    printf("Erro Semantico: Variavel '%s' nao e do tipo string!\n", ((Atrib*)a)->s);
                } else if(tabela[pos].eh_vetor){
                    printf("Erro Semantico: %s e um vetor exige um indice.\n", ((Atrib*)a)->s);
                } else {
                    strcpy(tabela[pos].str_val, ((Atrib*)a)->txt);
                }
                return 0;

            case NODE_VALOR_VAR:
                pos = buscar_simbolo(((NomeVariavel*)a)->var);
                if (pos == -1) {
                    printf("Erro Semantico: Variavel '%s' nao declarada!\n", ((NomeVariavel*)a)->var);
                    return 0;
                }
                if (tabela[pos].eh_vetor) {
                    printf("Erro Semantico: '%s' e um vetor e exige um indice!\n", ((NomeVariavel*)a)->var);
                    return 0;
                }
                if (tabela[pos].tipo == 3) {
                    printf("Erro Semantico: Variavel string '%s' nao pode ser usada em calculo!\n", ((NomeVariavel*)a)->var);
                    return 0;
                }
                return tabela[pos].valor;

            case NODE_LEIA:
                pos = buscar_simbolo(((NomeVariavel*)a)->var);
                if (pos == -1) {
                    printf("Erro Semantico: Variavel '%s' nao declarada!\n", ((NomeVariavel*)a)->var);
                } else if (tabela[pos].tipo == 3) {
                    scanf(" %255[^\n]", tabela[pos].str_val);
                } else if (tabela[pos].eh_vetor) {
                    printf("Erro Semantico: '%s' e um vetor e exige um indice!\n", ((NomeVariavel*)a)->var);
                } else {
                    float entrada;
                    scanf("%f", &entrada);
                    tabela[pos].valor = (tabela[pos].tipo == 1) ? (int)entrada : entrada;
                }
                return 0;

            case NODE_PRINT_EXP: {
                if (a->left->nodetype == NODE_VALOR_VAR) {
                    pos = buscar_simbolo(((NomeVariavel*)a->left)->var);
                    if (pos != -1) {
                        if (tabela[pos].tipo == 3) {
                            printf("%s", tabela[pos].str_val);
                            return 0;
                        } else if (tabela[pos].tipo == 1) {
                            printf("%d", (int)tabela[pos].valor);
                            return 0;
                        }
                    }
                } else if (a->left->nodetype == NODE_VALOR_VET) {
                    float v = eval(a->left);
                    pos = buscar_simbolo(((VetorNode*)a->left)->nome);
                    if (pos != -1 && tabela[pos].tipo == 1) {
                        printf("%d", (int)v);
                        return 0;
                    }
                    printf("%.2f", v);
                    return 0;
                }
                printf("%.2f", eval(a->left));
                return 0;
            }

            case NODE_IMPRIMIR:
                eval(a->left);
                printf("\n");
                return 0;

            case NODE_IMPRIMIR_CALC:
                printf("= %.2f\n", eval(a->left));
                return 0;

            case NODE_IF:
                if (eval(((Flow*)a)->cond) == 1) {
                    if (((Flow*)a)->tl) v = eval(((Flow*)a)->tl);
                } else {
                    if (((Flow*)a)->el) v = eval(((Flow*)a)->el);
                }
                return v;

            case NODE_WHILE:
                while (eval(((Flow*)a)->cond) == 1) {
                    if (((Flow*)a)->tl) v = eval(((Flow*)a)->tl);
                }
                return v;

            case NODE_BLOCO:
                eval(a->left);
                return eval(a->right);
            
            case NODE_AND:
                return (eval(a->left) != 0 && eval(a->right) != 0) ? 1 : 0;

            case NODE_OR:
                return (eval(a->left) != 0 || eval(a->right) != 0) ? 1 : 0;

            case NODE_NOT:
                return (eval(a->left) == 0) ? 1 : 0;

            case NODE_DECL_VET: {
                VetorNode *vn = (VetorNode*)a;
                if (vn->tipo_vet == 3) {
                    printf("Erro Semantico: Vetor de string nao suportado para '%s'!\n", vn->nome);
                    return 0;
                }
                if (vn->tamanho <= 0) {
                    printf("Erro Semantico: Tamanho invalido para o vetor '%s'!\n", vn->nome);
                    return 0;
                }
                inserir_simbolo(vn->nome, vn->tipo_vet);
                pos = buscar_simbolo(vn->nome);
                tabela[pos].eh_vetor = 1;
                tabela[pos].tamanho = vn->tamanho;
                tabela[pos].vet_val = (float*)calloc(vn->tamanho, sizeof(float));
                return 0;
            }

            case NODE_ATRIB_VET: {
                VetorNode *vn = (VetorNode*)a;
                pos = buscar_simbolo(vn->nome);
                int idx = (int)eval(vn->indice);
                float val = eval(vn->valor);
                if (pos == -1 || !tabela[pos].eh_vetor) {
                    printf("Erro Semantico: '%s' nao foi declarado como vetor!\n", vn->nome);
                } else if (idx < 0 || idx >= tabela[pos].tamanho) {
                    printf("Erro Semantico: Indice %d fora dos limites do vetor '%s' [0..%d]!\n", idx, vn->nome, tabela[pos].tamanho - 1);
                } else {
                    tabela[pos].vet_val[idx] = (tabela[pos].tipo == 1) ? (int)val : val;
                }
                return val;
            }

            case NODE_VALOR_VET: {
                VetorNode *vn = (VetorNode*)a;
                pos = buscar_simbolo(vn->nome);
                int idx = (int)eval(vn->indice);
                if (pos == -1 || !tabela[pos].eh_vetor) {
                    printf("Erro Semantico: '%s' nao foi declarado como vetor!\n", vn->nome);
                    return 0;
                }
                if (idx < 0 || idx >= tabela[pos].tamanho) {
                    printf("Erro Semantico: Indice %d fora dos limites do vetor '%s' [0..%d]!\n", idx, vn->nome, tabela[pos].tamanho - 1);
                    return 0;
                }
                return tabela[pos].vet_val[idx];
            }

            case NODE_LEIA_VET: {
                VetorNode *vn = (VetorNode*)a;
                pos = buscar_simbolo(vn->nome);
                int idx = (int)eval(vn->indice);
                if (pos == -1 || !tabela[pos].eh_vetor) {
                    printf("Erro Semantico: '%s' nao foi declarado como vetor!\n", vn->nome);
                } else if (idx < 0 || idx >= tabela[pos].tamanho) {
                    printf("Erro Semantico: Indice %d fora dos limites do vetor '%s' [0..%d]!\n", idx, vn->nome, tabela[pos].tamanho - 1);
                } else {
                    float entrada;
                    scanf("%f", &entrada);
                    tabela[pos].vet_val[idx] = (tabela[pos].tipo == 1) ? (int)entrada : entrada;
                }
                return 0;
            }
        }
        return v;
    }


/* Line 189 of yacc.c  */
#line 517 "sintatico.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     INI = 258,
     FIM = 259,
     SAIDA = 260,
     ENTRADA = 261,
     TK_RAIZ = 262,
     IF = 263,
     ELSE = 264,
     WHILE = 265,
     AND = 266,
     OR = 267,
     NOT = 268,
     TIPO = 269,
     CMP = 270,
     VALOR = 271,
     VAR = 272,
     TXT = 273,
     UMINUS = 274
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 214 of yacc.c  */
#line 444 "sintatico.y"

    float real;
    int inteiro;
    char str[100];
    struct ast *a;



/* Line 214 of yacc.c  */
#line 581 "sintatico.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 593 "sintatico.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int yyi)
#else
static int
YYID (yyi)
    int yyi;
#endif
{
  return yyi;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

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
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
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
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)				\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack_alloc, Stack, yysize);			\
	Stack = &yyptr->Stack_alloc;					\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  34
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   382

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  34
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  10
/* YYNRULES -- Number of rules.  */
#define YYNRULES  42
/* YYNRULES -- Number of states.  */
#define YYNSTATES  100

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   274

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      25,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      27,    28,    21,    19,    33,    20,     2,    22,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    26,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    31,     2,    32,    23,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    29,     2,    30,     2,     2,     2,     2,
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
      15,    16,    17,    18,    24
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint8 yyprhs[] =
{
       0,     0,     3,     7,     9,    12,    14,    16,    19,    21,
      24,    27,    31,    35,    40,    45,    53,    65,    73,    79,
      86,    94,    96,   100,   102,   106,   108,   110,   112,   116,
     120,   124,   128,   132,   136,   140,   144,   147,   150,   155,
     159,   161,   163
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      35,     0,    -1,     3,    36,     4,    -1,    36,    -1,    36,
      37,    -1,    37,    -1,    38,    -1,    43,    25,    -1,    25,
      -1,     1,    25,    -1,    39,    40,    -1,    17,    26,    43,
      -1,    17,    26,    18,    -1,     5,    27,    41,    28,    -1,
       6,    27,    17,    28,    -1,     8,    27,    43,    28,    29,
      36,    30,    -1,     8,    27,    43,    28,    29,    36,    30,
       9,    29,    36,    30,    -1,    10,    27,    43,    28,    29,
      36,    30,    -1,    39,    17,    31,    16,    32,    -1,    17,
      31,    43,    32,    26,    43,    -1,     6,    27,    17,    31,
      43,    32,    28,    -1,    14,    -1,    40,    33,    17,    -1,
      17,    -1,    41,    33,    42,    -1,    42,    -1,    18,    -1,
      43,    -1,    43,    19,    43,    -1,    43,    20,    43,    -1,
      43,    21,    43,    -1,    43,    22,    43,    -1,    43,    23,
      43,    -1,    43,    15,    43,    -1,    43,    11,    43,    -1,
      43,    12,    43,    -1,    13,    43,    -1,    20,    43,    -1,
       7,    27,    43,    28,    -1,    27,    43,    28,    -1,    16,
      -1,    17,    -1,    17,    31,    43,    32,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   469,   469,   470,   473,   474,   477,   478,   479,   480,
     483,   487,   490,   493,   496,   499,   502,   505,   508,   511,
     514,   519,   522,   523,   526,   527,   530,   531,   534,   535,
     536,   537,   538,   539,   540,   541,   542,   543,   544,   545,
     546,   547,   548
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "INI", "FIM", "SAIDA", "ENTRADA",
  "TK_RAIZ", "IF", "ELSE", "WHILE", "AND", "OR", "NOT", "TIPO", "CMP",
  "VALOR", "VAR", "TXT", "'+'", "'-'", "'*'", "'/'", "'^'", "UMINUS",
  "'\\n'", "'='", "'('", "')'", "'{'", "'}'", "'['", "']'", "','",
  "$accept", "PROGRAMA", "comandos", "linha", "cod", "tipo", "lista_var",
  "lista", "elemento", "E", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,    43,
      45,    42,    47,    94,   274,    10,    61,    40,    41,   123,
     125,    91,    93,    44
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    34,    35,    35,    36,    36,    37,    37,    37,    37,
      38,    38,    38,    38,    38,    38,    38,    38,    38,    38,
      38,    39,    40,    40,    41,    41,    42,    42,    43,    43,
      43,    43,    43,    43,    43,    43,    43,    43,    43,    43,
      43,    43,    43
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     3,     1,     2,     1,     1,     2,     1,     2,
       2,     3,     3,     4,     4,     7,    11,     7,     5,     6,
       7,     1,     3,     1,     3,     1,     1,     1,     3,     3,
       3,     3,     3,     3,     3,     3,     2,     2,     4,     3,
       1,     1,     4
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,    21,
      40,    41,     0,     8,     0,     0,     0,     5,     6,     0,
       0,     9,     0,     0,     0,     0,     0,     0,    41,    36,
       0,     0,    37,     0,     1,     4,    23,    10,     0,     0,
       0,     0,     0,     0,     0,     0,     7,     2,    26,     0,
      25,    27,     0,     0,     0,     0,     0,    12,    11,     0,
      39,     0,     0,    34,    35,    33,    28,    29,    30,    31,
      32,    13,     0,    14,     0,    38,     0,     0,     0,    42,
       0,    22,    24,     0,     0,     0,    42,     0,    18,     0,
       0,     0,    19,    20,    15,    17,     0,     0,     0,    16
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
      -1,    15,    16,    17,    18,    19,    37,    49,    50,    20
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -25
static const yytype_int16 yypact[] =
{
     162,   -10,   210,   -24,    -5,     3,    14,    15,   109,   -25,
     -25,   -22,   109,   -25,   109,    45,    46,   -25,   -25,    31,
     344,   -25,   187,   266,    33,   109,   109,   109,    24,   -25,
     278,   109,   -25,   288,   -25,   -25,    26,    25,   109,   109,
     109,   109,   109,   109,   109,   109,   -25,   -25,   -25,    11,
     -25,   359,    12,   302,   316,   330,   109,   -25,   359,   221,
     -25,    48,    44,    -9,     6,   255,    47,    47,    49,    49,
     -25,   -25,   266,   -25,   109,   -25,    50,    60,   235,    52,
      42,   -25,   -25,   249,   210,   210,   -25,   109,   -25,    63,
      80,   107,   359,   -25,    66,   -25,    69,   210,   134,   -25
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -25,   -25,    -2,   -14,   -25,   -25,   -25,   -25,    20,    -7
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -4
static const yytype_int8 yytable[] =
{
      22,    29,    35,    23,    30,    32,    40,    33,    35,    31,
      41,    42,    43,    44,    45,    21,    51,    38,    53,    54,
      55,    40,    24,    58,    59,    41,    42,    43,    44,    45,
      25,    63,    64,    65,    66,    67,    68,    69,    70,    71,
      73,    26,    27,    74,    72,    34,    -3,     1,    36,    78,
      52,     3,     4,     5,     6,    56,     7,    61,    62,     8,
       9,    81,    10,    11,    80,    51,    12,    83,    43,    44,
      45,    13,    45,    14,    88,    96,    35,    35,    87,    84,
      92,     1,    90,    91,    35,     3,     4,     5,     6,    85,
       7,    93,    82,     8,     9,    98,    10,    11,    97,     0,
      12,     0,     0,     0,     0,    13,     0,    14,     1,     0,
      94,     0,     3,     4,     5,     6,     5,     7,     0,     0,
       8,     9,     8,    10,    11,    10,    28,    12,     0,    12,
       0,     0,    13,     0,    14,     1,    14,    95,     0,     3,
       4,     5,     6,     0,     7,     0,     0,     8,     9,     0,
      10,    11,     0,     0,    12,     0,     0,     0,     0,    13,
       0,    14,     0,     1,    99,     2,     0,     3,     4,     5,
       6,     0,     7,     0,     0,     8,     9,     0,    10,    11,
       0,     0,    12,     0,     0,     0,     0,    13,     1,    14,
       0,    47,     3,     4,     5,     6,     0,     7,     0,     0,
       8,     9,     0,    10,    11,     0,     0,    12,     0,     0,
       0,     1,    13,     0,    14,     3,     4,     5,     6,     0,
       7,     0,     0,     8,     9,     0,    10,    11,     0,     0,
      12,     0,    38,    39,     0,    13,    40,    14,     0,     0,
      41,    42,    43,    44,    45,     0,    38,    39,     0,     0,
      40,     0,     0,    79,    41,    42,    43,    44,    45,     0,
      38,    39,     0,     0,    40,     0,     0,    86,    41,    42,
      43,    44,    45,     5,    41,    42,    43,    44,    45,     8,
       0,    89,    10,    28,    48,     5,    12,     0,     0,     0,
       0,     8,     0,    14,    10,    28,    57,     0,    12,    38,
      39,     0,     0,    40,     0,    14,     0,    41,    42,    43,
      44,    45,     0,    38,    39,     0,    60,    40,     0,     0,
       0,    41,    42,    43,    44,    45,     0,    38,    39,     0,
      75,    40,     0,     0,     0,    41,    42,    43,    44,    45,
       0,    38,    39,     0,    76,    40,     0,     0,     0,    41,
      42,    43,    44,    45,     0,    38,    39,     0,    77,    40,
       0,     0,     0,    41,    42,    43,    44,    45,     0,    46,
      38,    39,     0,     0,    40,     0,     0,     0,    41,    42,
      43,    44,    45
};

static const yytype_int8 yycheck[] =
{
       2,     8,    16,    27,    26,    12,    15,    14,    22,    31,
      19,    20,    21,    22,    23,    25,    23,    11,    25,    26,
      27,    15,    27,    30,    31,    19,    20,    21,    22,    23,
      27,    38,    39,    40,    41,    42,    43,    44,    45,    28,
      28,    27,    27,    31,    33,     0,     0,     1,    17,    56,
      17,     5,     6,     7,     8,    31,    10,    31,    33,    13,
      14,    17,    16,    17,    16,    72,    20,    74,    21,    22,
      23,    25,    23,    27,    32,     9,    90,    91,    26,    29,
      87,     1,    84,    85,    98,     5,     6,     7,     8,    29,
      10,    28,    72,    13,    14,    97,    16,    17,    29,    -1,
      20,    -1,    -1,    -1,    -1,    25,    -1,    27,     1,    -1,
      30,    -1,     5,     6,     7,     8,     7,    10,    -1,    -1,
      13,    14,    13,    16,    17,    16,    17,    20,    -1,    20,
      -1,    -1,    25,    -1,    27,     1,    27,    30,    -1,     5,
       6,     7,     8,    -1,    10,    -1,    -1,    13,    14,    -1,
      16,    17,    -1,    -1,    20,    -1,    -1,    -1,    -1,    25,
      -1,    27,    -1,     1,    30,     3,    -1,     5,     6,     7,
       8,    -1,    10,    -1,    -1,    13,    14,    -1,    16,    17,
      -1,    -1,    20,    -1,    -1,    -1,    -1,    25,     1,    27,
      -1,     4,     5,     6,     7,     8,    -1,    10,    -1,    -1,
      13,    14,    -1,    16,    17,    -1,    -1,    20,    -1,    -1,
      -1,     1,    25,    -1,    27,     5,     6,     7,     8,    -1,
      10,    -1,    -1,    13,    14,    -1,    16,    17,    -1,    -1,
      20,    -1,    11,    12,    -1,    25,    15,    27,    -1,    -1,
      19,    20,    21,    22,    23,    -1,    11,    12,    -1,    -1,
      15,    -1,    -1,    32,    19,    20,    21,    22,    23,    -1,
      11,    12,    -1,    -1,    15,    -1,    -1,    32,    19,    20,
      21,    22,    23,     7,    19,    20,    21,    22,    23,    13,
      -1,    32,    16,    17,    18,     7,    20,    -1,    -1,    -1,
      -1,    13,    -1,    27,    16,    17,    18,    -1,    20,    11,
      12,    -1,    -1,    15,    -1,    27,    -1,    19,    20,    21,
      22,    23,    -1,    11,    12,    -1,    28,    15,    -1,    -1,
      -1,    19,    20,    21,    22,    23,    -1,    11,    12,    -1,
      28,    15,    -1,    -1,    -1,    19,    20,    21,    22,    23,
      -1,    11,    12,    -1,    28,    15,    -1,    -1,    -1,    19,
      20,    21,    22,    23,    -1,    11,    12,    -1,    28,    15,
      -1,    -1,    -1,    19,    20,    21,    22,    23,    -1,    25,
      11,    12,    -1,    -1,    15,    -1,    -1,    -1,    19,    20,
      21,    22,    23
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     1,     3,     5,     6,     7,     8,    10,    13,    14,
      16,    17,    20,    25,    27,    35,    36,    37,    38,    39,
      43,    25,    36,    27,    27,    27,    27,    27,    17,    43,
      26,    31,    43,    43,     0,    37,    17,    40,    11,    12,
      15,    19,    20,    21,    22,    23,    25,     4,    18,    41,
      42,    43,    17,    43,    43,    43,    31,    18,    43,    43,
      28,    31,    33,    43,    43,    43,    43,    43,    43,    43,
      43,    28,    33,    28,    31,    28,    28,    28,    43,    32,
      16,    17,    42,    43,    29,    29,    32,    26,    32,    32,
      36,    36,    43,    28,    30,    30,     9,    29,    36,    30
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
#else
static void
yy_stack_print (yybottom, yytop)
    yytype_int16 *yybottom;
    yytype_int16 *yytop;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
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



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}

/* Prevent warnings from -Wmissing-prototypes.  */
#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*-------------------------.
| yyparse or yypush_parse.  |
`-------------------------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{


    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       `yyss': related to states.
       `yyvs': related to semantic values.

       Refer to the stacks thru separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */
  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss_alloc, yyss);
	YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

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
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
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
      if (yyn == 0 || yyn == YYTABLE_NINF)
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

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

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
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:

/* Line 1455 of yacc.c  */
#line 469 "sintatico.y"
    { eval((yyvsp[(2) - (3)].a)); ;}
    break;

  case 3:

/* Line 1455 of yacc.c  */
#line 470 "sintatico.y"
    { eval((yyvsp[(1) - (1)].a)); ;}
    break;

  case 4:

/* Line 1455 of yacc.c  */
#line 473 "sintatico.y"
    { (yyval.a) = newast(NODE_BLOCO, (yyvsp[(1) - (2)].a), (yyvsp[(2) - (2)].a)); ;}
    break;

  case 5:

/* Line 1455 of yacc.c  */
#line 474 "sintatico.y"
    { (yyval.a) = (yyvsp[(1) - (1)].a); ;}
    break;

  case 6:

/* Line 1455 of yacc.c  */
#line 477 "sintatico.y"
    { (yyval.a) = (yyvsp[(1) - (1)].a); ;}
    break;

  case 7:

/* Line 1455 of yacc.c  */
#line 478 "sintatico.y"
    { (yyval.a) = newast(NODE_IMPRIMIR_CALC, (yyvsp[(1) - (2)].a), NULL); ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 479 "sintatico.y"
    { (yyval.a) = NULL; ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 480 "sintatico.y"
    { yyerrok; (yyval.a) = NULL; ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 483 "sintatico.y"
    {
        definir_tipo((yyvsp[(2) - (2)].a), (yyvsp[(1) - (2)].inteiro));
        (yyval.a) = (yyvsp[(2) - (2)].a);
     ;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 487 "sintatico.y"
    {
        (yyval.a) = newatrib((yyvsp[(1) - (3)].str), (yyvsp[(3) - (3)].a));
     ;}
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 490 "sintatico.y"
    {
        (yyval.a) = newatrib_str((yyvsp[(1) - (3)].str), (yyvsp[(3) - (3)].str));
     ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 493 "sintatico.y"
    {
        (yyval.a) = newast(NODE_IMPRIMIR, (yyvsp[(3) - (4)].a), NULL);
     ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 496 "sintatico.y"
    {
        (yyval.a) = newvari(NODE_LEIA, (yyvsp[(3) - (4)].str), 0);
     ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 499 "sintatico.y"
    {
        (yyval.a) = newflow(NODE_IF, (yyvsp[(3) - (7)].a), (yyvsp[(6) - (7)].a), NULL);
     ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 502 "sintatico.y"
    {
        (yyval.a) = newflow(NODE_IF, (yyvsp[(3) - (11)].a), (yyvsp[(6) - (11)].a), (yyvsp[(10) - (11)].a));
     ;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 505 "sintatico.y"
    {
        (yyval.a) = newflow(NODE_WHILE, (yyvsp[(3) - (7)].a), (yyvsp[(6) - (7)].a), NULL);
     ;}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 508 "sintatico.y"
    {
        (yyval.a) = newvetor(NODE_DECL_VET, (yyvsp[(2) - (5)].str), (yyvsp[(1) - (5)].inteiro), (int)(yyvsp[(4) - (5)].real), NULL, NULL);
     ;}
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 511 "sintatico.y"
    {
        (yyval.a) = newvetor(NODE_ATRIB_VET, (yyvsp[(1) - (6)].str), 0, 0, (yyvsp[(3) - (6)].a), (yyvsp[(6) - (6)].a));
     ;}
    break;

  case 20:

/* Line 1455 of yacc.c  */
#line 514 "sintatico.y"
    {
        (yyval.a) = newvetor(NODE_LEIA_VET, (yyvsp[(3) - (7)].str), 0, 0, (yyvsp[(5) - (7)].a), NULL);
     ;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 519 "sintatico.y"
    { (yyval.inteiro) = (yyvsp[(1) - (1)].inteiro); ;}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 522 "sintatico.y"
    { (yyval.a) = newast(NODE_BLOCO, (yyvsp[(1) - (3)].a), newvari(NODE_VAR, (yyvsp[(3) - (3)].str), 0)); ;}
    break;

  case 23:

/* Line 1455 of yacc.c  */
#line 523 "sintatico.y"
    { (yyval.a) = newvari(NODE_VAR, (yyvsp[(1) - (1)].str), 0); ;}
    break;

  case 24:

/* Line 1455 of yacc.c  */
#line 526 "sintatico.y"
    { (yyval.a) = newast(NODE_BLOCO, (yyvsp[(1) - (3)].a), (yyvsp[(3) - (3)].a)); ;}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 527 "sintatico.y"
    { (yyval.a) = (yyvsp[(1) - (1)].a); ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 530 "sintatico.y"
    { (yyval.a) = newtxt((yyvsp[(1) - (1)].str)); ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 531 "sintatico.y"
    { (yyval.a) = newast(NODE_PRINT_EXP, (yyvsp[(1) - (1)].a), NULL); ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 534 "sintatico.y"
    { (yyval.a) = newast(NODE_SOMA, (yyvsp[(1) - (3)].a), (yyvsp[(3) - (3)].a)); ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 535 "sintatico.y"
    { (yyval.a) = newast(NODE_SUB, (yyvsp[(1) - (3)].a), (yyvsp[(3) - (3)].a)); ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 536 "sintatico.y"
    { (yyval.a) = newast(NODE_MULT, (yyvsp[(1) - (3)].a), (yyvsp[(3) - (3)].a)); ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 537 "sintatico.y"
    { (yyval.a) = newast(NODE_DIV, (yyvsp[(1) - (3)].a), (yyvsp[(3) - (3)].a)); ;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 538 "sintatico.y"
    { (yyval.a) = newast(NODE_POT, (yyvsp[(1) - (3)].a), (yyvsp[(3) - (3)].a)); ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 539 "sintatico.y"
    { (yyval.a) = newcmp((yyvsp[(2) - (3)].inteiro), (yyvsp[(1) - (3)].a), (yyvsp[(3) - (3)].a)); ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 540 "sintatico.y"
    { (yyval.a) = newast(NODE_AND, (yyvsp[(1) - (3)].a), (yyvsp[(3) - (3)].a)); ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 541 "sintatico.y"
    { (yyval.a) = newast(NODE_OR, (yyvsp[(1) - (3)].a), (yyvsp[(3) - (3)].a)); ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 542 "sintatico.y"
    { (yyval.a) = newast(NODE_NOT, (yyvsp[(2) - (2)].a), NULL); ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 543 "sintatico.y"
    { (yyval.a) = newast(NODE_NEG, (yyvsp[(2) - (2)].a), NULL); ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 544 "sintatico.y"
    { (yyval.a) = newast(NODE_RAIZ, (yyvsp[(3) - (4)].a), NULL); ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 545 "sintatico.y"
    { (yyval.a) = (yyvsp[(2) - (3)].a); ;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 546 "sintatico.y"
    { (yyval.a) = newvalor((yyvsp[(1) - (1)].real)); ;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 547 "sintatico.y"
    { (yyval.a) = newvari(NODE_VALOR_VAR, (yyvsp[(1) - (1)].str), 0); ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 548 "sintatico.y"
    { (yyval.a) = newvetor(NODE_VALOR_VET, (yyvsp[(1) - (4)].str), 0, 0, (yyvsp[(3) - (4)].a), NULL); ;}
    break;



/* Line 1455 of yacc.c  */
#line 2224 "sintatico.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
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

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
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
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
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
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#if !defined(yyoverflow) || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}



/* Line 1675 of yacc.c  */
#line 551 "sintatico.y"


int main(int argc, char **argv) {
    extern FILE *yyin;

    if (argc > 1) {
        char *ext = strrchr(argv[1], '.');
        if (!ext || strcmp(ext, ".rush") != 0) {
            printf("Erro: Extensao invalida! Use arquivos .rush\n");
            return 1;
        }

        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("Erro ao abrir o ficheiro");
            return 1;
        }
    } else {
        yyin = fopen("cod_fonte.rush", "r");
        if (!yyin) {
            printf("Ficheiro nao encontrado. Modo interativo (teclado):\n");
            yyin = stdin;
        }
    }

    yyparse();

    if (yyin && yyin != stdin) {
        fclose(yyin);
    }

    return 0;
}
