.SUFFIXES:

TARGET = myparser

all: basiccodegen.y basiccodegen.l basiccodegen.c
	yacc -d basiccodegen.y
	lex basiccodegen.l
	gcc -o $(TARGET) y.tab.c lex.yy.c basiccodegen.c -ll

run: all
	./$(TARGET) decl.c

clean:
	-rm -f $(TARGET) lex.yy.c y.tab.c y.tab.h