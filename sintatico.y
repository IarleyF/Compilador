%{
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
        NODE_DECL_VET, NODE_ATRIB_VET, NODE_VALOR_VET, NODE_LEIA_VET, NODE_ATRIB_VET_STR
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
        int tipo; /* 1 = int, 2 = float, 3 = string */
        int eh_vetor;
        int tamanho;
        float * vet_val;
        char (*vet_str)[256]; /* armazena elementos se tipo == 3 */
    } Simbolo;

    typedef struct {
        int nodetype;
        char nome[50];
        int tipo_vet;
        int tamanho;
        Ast *indice;
        Ast *valor;
        char txt[256];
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
        tabela[total_simbolos].vet_val = NULL;
        tabela[total_simbolos].vet_str = NULL;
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

    Ast *newvetor_str(char *nome, Ast *indice, char *txt) {
    VetorNode *n = (VetorNode*)malloc(sizeof(VetorNode));
    n->nodetype = NODE_ATRIB_VET_STR;
    strcpy(n->nome, nome);
    n->tipo_vet = 3;
    n->tamanho = 0;
    n->indice = indice;
    n->valor = NULL;
    strcpy(n->txt, txt);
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
                    VetorNode *vn = (VetorNode*)a->left;
                    pos = buscar_simbolo(vn->nome);
                    if (pos != -1 && tabela[pos].eh_vetor && tabela[pos].tipo == 3) {
                        int idx = (int)eval(vn->indice);
                        if (idx < 0 || idx >= tabela[pos].tamanho) {
                            printf("Erro Semantico: Indice %d fora dos limites do vetor '%s' [0..%d]!\n", idx, vn->nome, tabela[pos].tamanho - 1);
                            return 0;
                        }
                        printf("%s", tabela[pos].vet_str[idx]);
                        return 0;
                    }
                    float v = eval(a->left);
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
                if (vn->tamanho <= 0) {
                    printf("Erro Semantico: Tamanho invalido para o vetor '%s'!\n", vn->nome);
                    return 0;
                }
                inserir_simbolo(vn->nome, vn->tipo_vet);
                pos = buscar_simbolo(vn->nome);
                tabela[pos].eh_vetor = 1;
                tabela[pos].tamanho = vn->tamanho;
                if (vn->tipo_vet == 3) {
                    tabela[pos].vet_str = calloc(vn->tamanho, sizeof(*tabela[pos].vet_str));
                } else {
                    tabela[pos].vet_val = (float*)calloc(vn->tamanho, sizeof(float));
                }
                return 0;
            }

            case NODE_ATRIB_VET: {
                VetorNode *vn = (VetorNode*)a;
                pos = buscar_simbolo(vn->nome);
                int idx = (int)eval(vn->indice);
                float val = eval(vn->valor);
                if (pos == -1 || !tabela[pos].eh_vetor) {
                    printf("Erro Semantico: '%s' nao foi declarado como vetor!\n", vn->nome);
                } else if (tabela[pos].tipo == 3) {
                    printf("Erro Semantico: Nao e possivel atribuir numero ao vetor de string '%s'!\n", vn->nome);
                } else if (idx < 0 || idx >= tabela[pos].tamanho) {
                    printf("Erro Semantico: Indice %d fora dos limites do vetor '%s' [0..%d]!\n", idx, vn->nome, tabela[pos].tamanho - 1);
                } else {
                    tabela[pos].vet_val[idx] = (tabela[pos].tipo == 1) ? (int)val : val;
                }
                return val;
            }

            case NODE_ATRIB_VET_STR: {
                VetorNode *vn = (VetorNode*)a;
                pos = buscar_simbolo(vn->nome);
                int idx = (int)eval(vn->indice);
                if (pos == -1 || !tabela[pos].eh_vetor) {
                    printf("Erro Semantico: '%s' nao foi declarado como vetor!\n", vn->nome);
                } else if (tabela[pos].tipo != 3) {
                    printf("Erro Semantico: Vetor '%s' nao e do tipo string!\n", vn->nome);
                } else if (idx < 0 || idx >= tabela[pos].tamanho) {
                    printf("Erro Semantico: Indice %d fora dos limites do vetor '%s' [0..%d]!\n", idx, vn->nome, tabela[pos].tamanho - 1);
                } else {
                    strcpy(tabela[pos].vet_str[idx], vn->txt);
                }
                return 0;
            }

            case NODE_VALOR_VET: {
                VetorNode *vn = (VetorNode*)a;
                pos = buscar_simbolo(vn->nome);
                int idx = (int)eval(vn->indice);
                if (pos == -1 || !tabela[pos].eh_vetor) {
                    printf("Erro Semantico: '%s' nao foi declarado como vetor!\n", vn->nome);
                    return 0;
                }
                if (tabela[pos].tipo == 3) {
                    printf("Erro Semantico: Vetor de string '%s' nao pode ser usado em calculo!\n", vn->nome);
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
                } else if (tabela[pos].tipo == 3) {
                    scanf(" %255[^\n]", tabela[pos].vet_str[idx]);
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
%}

%union {
    float real;
    int inteiro;
    char str[100];
    struct ast *a;
}

%token INI FIM SAIDA ENTRADA TK_RAIZ IF ELSE WHILE AND OR NOT
%token <inteiro> TIPO CMP
%token <real> VALOR
%token <str> VAR TXT

%left OR
%left AND
%left CMP
%left '+' '-'
%left '*' '/'
%left '^'
%right UMINUS NOT

%type <a> PROGRAMA comandos linha cod lista_var lista elemento E
%type <inteiro> tipo

%%

PROGRAMA: INI comandos FIM  { eval($2); }
        | comandos          { eval($1); }
        ;

comandos: comandos linha    { $$ = newast(NODE_BLOCO, $1, $2); }
        | linha             { $$ = $1; }
        ;

linha: cod                  { $$ = $1; }
     | E '\n'               { $$ = newast(NODE_IMPRIMIR_CALC, $1, NULL); }
     | '\n'                 { $$ = NULL; }
     | error '\n'           { yyerrok; $$ = NULL; }
     ;

cod: tipo lista_var {
        definir_tipo($2, $1);
        $$ = $2;
     }
   | VAR '=' E {
        $$ = newatrib($1, $3);
     }
   | VAR '=' TXT {
        $$ = newatrib_str($1, $3);
     }
   | SAIDA '(' lista ')' {
        $$ = newast(NODE_IMPRIMIR, $3, NULL);
     }
   | ENTRADA '(' VAR ')' {
        $$ = newvari(NODE_LEIA, $3, 0);
     }
   | IF '(' E ')' '{' comandos '}' {
        $$ = newflow(NODE_IF, $3, $6, NULL);
     }
   | IF '(' E ')' '{' comandos '}' ELSE '{' comandos '}' {
        $$ = newflow(NODE_IF, $3, $6, $10);
     }
   | WHILE '(' E ')' '{' comandos '}' {
        $$ = newflow(NODE_WHILE, $3, $6, NULL);
     }
   | tipo VAR '[' VALOR ']' {
        $$ = newvetor(NODE_DECL_VET, $2, $1, (int)$4, NULL, NULL);
     }
   | VAR '[' E ']' '=' E {
        $$ = newvetor(NODE_ATRIB_VET, $1, 0, 0, $3, $6);
     }
   | ENTRADA '(' VAR '[' E ']' ')' {
        $$ = newvetor(NODE_LEIA_VET, $3, 0, 0, $5, NULL);
     }
   | VAR '[' E ']' '=' TXT {
        $$ = newvetor_str($1, $3, $6);
     }
   ;

tipo: TIPO  { $$ = $1; }
    ;

lista_var: lista_var ',' VAR    { $$ = newast(NODE_BLOCO, $1, newvari(NODE_VAR, $3, 0)); }
         | VAR                  { $$ = newvari(NODE_VAR, $1, 0); }
         ;

lista: lista ',' elemento   { $$ = newast(NODE_BLOCO, $1, $3); }
     | elemento             { $$ = $1; }
     ;

elemento: TXT   { $$ = newtxt($1); }
        | E     { $$ = newast(NODE_PRINT_EXP, $1, NULL); }
        ;

E: E '+' E              { $$ = newast(NODE_SOMA, $1, $3); }
 | E '-' E              { $$ = newast(NODE_SUB, $1, $3); }
 | E '*' E              { $$ = newast(NODE_MULT, $1, $3); }
 | E '/' E              { $$ = newast(NODE_DIV, $1, $3); }
 | E '^' E              { $$ = newast(NODE_POT, $1, $3); }
 | E CMP E              { $$ = newcmp($2, $1, $3); }
 | E AND E              { $$ = newast(NODE_AND, $1, $3); }
 | E OR E               { $$ = newast(NODE_OR, $1, $3); }
 | NOT E                { $$ = newast(NODE_NOT, $2, NULL); }
 | '-' E %prec UMINUS   { $$ = newast(NODE_NEG, $2, NULL); }
 | TK_RAIZ '(' E ')'    { $$ = newast(NODE_RAIZ, $3, NULL); }
 | '(' E ')'            { $$ = $2; }
 | VALOR                { $$ = newvalor($1); }
 | VAR                  { $$ = newvari(NODE_VALOR_VAR, $1, 0); }
 | VAR '[' E ']'        { $$ = newvetor(NODE_VALOR_VET, $1, 0, 0, $3, NULL); }
 ;

%%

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