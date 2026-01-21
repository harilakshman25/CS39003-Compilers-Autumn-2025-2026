.SUFFIXES:

TARGET = myparser

all: advcodegen.y advcodegen.l advcodegen.c
	yacc -d advcodegen.y
	lex advcodegen.l
	gcc -o $(TARGET) y.tab.c lex.yy.c advcodegen.c -ll

run: all
	./$(TARGET) decl.c

clean:
	-rm -f $(TARGET) lex.yy.c y.tab.c y.tab.h