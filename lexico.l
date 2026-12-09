%{
    #include <string.h>
    #include "sintatico.tab.h"
%}

%option noyywrap

DIG     [0-9]+(\.[0-9]+)?
ID      [a-zA-Z_][a-zA-Z0-9_]*
SAIDA   "imprima"
ENTRADA "leia"
TXT     \"[^\n"]*\"
INT     "int"
FLOAT   "float"
STRING  "string"
IF      "se"
ELSE    "senao"
WHILE   "enquanto"
AND "&&"|"e"
OR "||"|"ou"
NOT "!"|"not"|"nao"
 
%%

{DIG} {
    yylval.real = atof(yytext); 
    return VALOR;
}

{TXT} {
    int tamanho = strlen(yytext);
    strncpy(yylval.str, yytext + 1, tamanho - 2);
    yylval.str[tamanho - 2] = '\0';
    return TXT;
}

"INICIO"    { return INI; }
"FIM"       { return FIM; }
{SAIDA}     { return SAIDA; }
{ENTRADA}   { return ENTRADA; }
"raiz"      { return TK_RAIZ; }

{IF}        { return IF; }
{ELSE}      { return ELSE; }
{WHILE}     { return WHILE; }

{AND}       { return AND; }
{OR}        { return OR; }
{NOT}       { return NOT; }

{INT}       { yylval.inteiro = 1; return TIPO; } /* 1 = int */
{FLOAT}     { yylval.inteiro = 2; return TIPO; } /* 2 = float */
{STRING}    { yylval.inteiro = 3; return TIPO; } /* 3 = string */

{ID} {
    strcpy(yylval.str, yytext);
    return VAR;
}

">"         { yylval.inteiro = 1; return CMP; }
"<"         { yylval.inteiro = 2; return CMP; }
">="        { yylval.inteiro = 3; return CMP; }
"<="        { yylval.inteiro = 4; return CMP; }
"=="        { yylval.inteiro = 5; return CMP; }
"!="        { yylval.inteiro = 6; return CMP; }

"//".*                      { ; }
"/*"([^*]|\*+[^*/])*\*+"/"  { ; }

[-+*/=,_()^{}\[\]] { return *yytext; }

\n          { return '\n'; }
[\ \t\r]*   { ; }
.           { printf("Caractere nao reconhecido: (%s)\n", yytext); }

%%