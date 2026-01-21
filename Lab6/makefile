.SUFFIXES:

TARGET = myparser

all: ctype.y ctype.l ctype.c
	yacc -d ctype.y
	lex ctype.l
	gcc -o $(TARGET) y.tab.c lex.yy.c ctype.c -ll

run: all
	./$(TARGET) decl.c

clean:
	-rm -f $(TARGET) lex.yy.c y.tab.c y.tab.h