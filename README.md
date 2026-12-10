# Linguagem de Programação Rush (`.rush`)

Compilador/Interpretador baseado em Árvore Sintática Abstrata (**AST**) desenvolvido como projeto final da disciplina de **Compiladores** do curso de Bacharelado em Ciência da Computação — **IFCE (Campus Aracati)**.

---

## 1. Visão Geral e Arquitetura

* **Nome da Linguagem:** Rush
* **Extensão Oficial:** `.rush`
* **Analisador Léxico:** Flex (`lexico.l`)
* **Analisador Sintático e Semântico:** Bison (`sintatico.y`)
* **Modelo de Execução:** Construção de **Árvore Sintática Abstrata (AST)** seguida de caminhamento em **pós-ordem** (*post-order traversal*) por meio da função `eval()`, acompanhada de uma **Tabela de Símbolos** com tipagem estática e verificações semânticas em tempo de execução.

---

## 2. Como Compilar e Executar

### Pré-requisitos
* `flex`
* `bison`
* `gcc` (com suporte à biblioteca matemática `-lm`)

### Windows
Utilizando o `makefile` incluso no projeto:
```bash
mingw32-make
```
Ou manualmente via terminal:
```bash
flex -i lexico.l
bison -d sintatico.y
gcc lex.yy.c sintatico.tab.c -o rush.exe -lm
```

### Linux

```bash
make
```

Modifique o `makefile` para esse:

```bash
all: lexico.l sintatico.y
	clear
	flex -i lexico.l
	bison -d sintatico.y
	gcc lex.yy.c sintatico.tab.c -o rush -lm
	./rush
```

### Execução
Para executar um arquivo fonte com extensão `.rush`:
```bash
./rush.exe seu_programa.rush
```
*(Caso nenhum argumento seja passado, o compilador busca por padrão o arquivo `cod_fonte.rush` no diretório atual).*

---

## 3. Especificação Léxica e Sintática

### 3.1 Estrutura Básica do Programa
Todo programa em Rush deve ser delimitado pelas palavras-chave `INICIO` e `FIM`:
```text
INICIO
    // Instruções do programa
FIM
```

### 3.2 Comentários
A linguagem suporta comentários de linha única e de múltiplas linhas (bloco), que são descartados durante a análise léxica:
```text
// Comentário de uma única linha

/* 
   Comentário de bloco
   que abrange múltiplas linhas
*/
```

### 3.3 Tipos de Dados e Declaração de Variáveis
A Rush trabalha com três tipos primitivos. É possível declarar uma variável por linha ou múltiplas variáveis do mesmo tipo separadas por vírgula:

| Palavra Reservada | Descrição | Exemplo |
| :--- | :--- | :--- |
| `int` | Números inteiros (truncamento automático em atribuições) | `int idade, contador` |
| `float` | Números de ponto flutuante (precisão simples) | `float nota, media` |
| `string` | Cadeia de caracteres delimitada por aspas duplas (`"..."`) | `string nome, titulo` |

### 3.4 Operadores Aritméticos e Funções Matemáticas
Respeitam a precedência matemática padrão (parênteses $\rightarrow$ unário/potência $\rightarrow$ multiplicação/divisão $\rightarrow$ adição/subtração):

| Operador | Operação | Exemplo |
| :---: | :--- | :--- |
| `+` | Adição | `a + b` |
| `-` | Subtração / Negação unária | `a - b` ou `-x` |
| `*` | Multiplicação | `a * b` |
| `/` | Divisão (com verificação de divisão por zero) | `a / b` |
| `^` | Potenciação | `base ^ expoente` |
| `raiz(x)` | Raiz quadrada (com verificação de número negativo) | `raiz(delta)` |

### 3.5 Operadores Relacionais e Lógicos Booleanos
As expressões lógicas avaliam para `1` (verdadeiro) ou `0` (falso) e aceitam tanto a notação simbólica quanto palavras-chave em português:

| Categoria | Operadores Aceitos | Significado |
| :--- | :--- | :--- |
| **Relacionais** | `>`, `<`, `>=`, `<=`, `==`, `!=` | Maior, menor, maior/igual, menor/igual, igual, diferente |
| **E Lógico** | `&&` ou `e` | Conjunção lógica (verdadeiro se ambos forem verdadeiros) |
| **OU Lógico** | `\|\|` ou `ou` | Disjunção lógica (verdadeiro se ao menos um for verdadeiro) |
| **NÃO Lógico** | `!` ou `nao` | Negação lógica (inverte o valor booleano) |

### 3.6 Entrada e Saída de Dados
* **Leitura (`leia`):** Lê valores do teclado para variáveis simples (`int`, `float`, `string`) ou posições de vetores numéricos.
  ```text
  leia(idade)
  leia(nome)
  leia(vetor[i])
  ```
* **Escrita (`imprima`):** Exibe textos literais e expressões/variáveis concatenadas por vírgula, com quebra de linha automática ao final. Variáveis `int` são formatadas sem casas decimais e `float` com duas casas decimais.
  ```text
  imprima("Resultado: ", soma, " | Media: ", media)
  ```

### 3.7 Estruturas de Controle
* **Condicional (`se` / `senao`):**
  ```text
  se (nota >= 7.0 e frequencia >= 75) {
      imprima("Aprovado")
  } senao {
      imprima("Em recuperacao")
  }
  ```
* **Repetição (`enquanto`):**
  ```text
  int i
  i = 0
  enquanto (i < 5) {
      imprima("Iteracao: ", i)
      i = i + 1
  }
  ```

### 3.8 Vetores (Arrays)
A linguagem suporta vetores unidimensionais dos tipos `int` e `float`, alocados dinamicamente via `calloc` e protegidos por verificação de limites (*bounds checking*) em tempo de execução:

```text
// Declaração de vetor numérico
float notas[3]
int i

// Atribuição indexada
notas[0] = 7.5
notas[1] = 8.5
notas[2] = 9.5

// Leitura e acesso em expressões
i = 0
enquanto (i < 3) {
    imprima("Nota [", i, "]: ", notas[i])
    i = i + 1
}
```

---

## 4. Análise Semântica e Tratamento de Erros

Durante a avaliação da AST, o compilador intercepta e reporta inconsistências semânticas sem interromper abruptamente a execução:
1. **Extensão de Arquivo:** Validação de extensão `.rush` na linha de comando.
2. **Declaração de Variáveis:** Alerta de redeclaração e erro ao utilizar variáveis não declaradas.
3. **Compatibilidade de Tipos:** Impede atribuir números a variáveis `string`, atribuir textos a variáveis numéricas ou utilizar `string` em expressões aritméticas.
4. **Segurança Matemática:** Bloqueia divisão por zero (`/ 0`) e raiz quadrada de números negativos (`raiz(-1)`).
5. **Segurança de Vetores:** Impede vetores de `string`, vetores com tamanho $\le 0$, uso de vetor sem índice (`v = 10`) e acesso fora dos limites declarados (`0` até `tamanho - 1`).

---

## 5. Exemplo de Problema Resolvido: Beecrowd 1103 (Alarme Despertador)

Abaixo está a solução completa do problema **Beecrowd 1103**, que calcula a quantidade de minutos de sono disponíveis entre o horário atual (`H1:M1`) e o horário do despertador (`H2:M2`), encerrando quando a entrada for `0 0 0 0`:

```text
INICIO
/* ==========================================================
   Beecrowd 1103 - Alarme Despertador
   Linguagem: Rush (.rush)
   Calcula os minutos de sono entre H1:M1 e H2:M2.
   Condicao de parada: 0 0 0 0
   ========================================================== */

string titulo
int h1, m1, h2, m2
int inicio_min, fim_min, minutos_dormidos
int ativo

titulo = "=== Beecrowd 1103: Alarme Despertador ==="
imprima(titulo)
imprima("Digite H1, M1, H2 e M2 (ou 0 0 0 0 para encerrar):")

ativo = 1

enquanto (ativo == 1) {
    leia(h1)
    leia(m1)
    leia(h2)
    leia(m2)

    // Verifica condicao de parada oficial do problema
    se (h1 == 0 e m1 == 0 e h2 == 0 e m2 == 0) {
        ativo = 0
        imprima("Execucao encerrada.")
    } senao {
        // Valida se os horarios estao dentro da faixa 00:00..23:59
        se (h1 < 0 ou h1 > 23 ou m1 < 0 ou m1 > 59 ou h2 < 0 ou h2 > 23 ou m2 < 0 ou m2 > 59) {
            imprima("Erro: Horario invalido! Use horas [0..23] e minutos [0..59].")
        } senao {
            // Converte os dois horarios para minutos totais desde 00:00
            inicio_min = (h1 * 60) + m1
            fim_min = (h2 * 60) + m2

            // Se acordar no dia seguinte, soma 24h (1440 minutos)
            se (fim_min <= inicio_min) {
                minutos_dormidos = (1440 - inicio_min) + fim_min
            } senao {
                minutos_dormidos = fim_min - inicio_min
            }

            imprima("Minutos para dormir: ", minutos_dormidos)
        }
    }
}
FIM
```