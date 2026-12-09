all: lexico.l sintatico.y
	cls
	flex -i lexico.l
	bison -d sintatico.y
	gcc lex.yy.c sintatico.tab.c -o rush.exe -lm
	.\rush.exe beecrowd_1235.rush