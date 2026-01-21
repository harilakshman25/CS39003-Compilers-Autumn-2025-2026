all: expr.y expr.l evalandset.c
	yacc -d expr.y
	lex expr.l
	gcc evalandset.c

run: all
	./a.out input.txt

clean:
	-rm -f a.out lex.yy.c y.tab.c y.tab.h
