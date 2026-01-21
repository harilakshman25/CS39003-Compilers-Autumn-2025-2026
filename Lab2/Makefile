all: parser

parser: lex.yy.c LLparser.cpp
	g++ lex.yy.c LLparser.cpp -o parser

lex.yy.c: tokens.l
	lex tokens.l

run: all
	./parser < input.txt

clean:
	rm -f lex.yy.c parser
