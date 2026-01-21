LEX=flex
CC=g++
CFLAGS=-g -Wall
LDFLAGS=-lfl
TARGET=A1_23CS10009
LEXSRC=A1_23CS10009.l
INPUT1=input1.txt
INPUT2=input2.txt
OUT1=output1.txt
OUT2=output2.txt

.PHONY: all clean run1 run2

all: $(TARGET)

$(TARGET): $(LEXSRC)
	$(LEX) $(LEXSRC)
	$(CC) $(CFLAGS) lex.yy.c $(LDFLAGS) -o $(TARGET)

run1: $(TARGET)
	./$(TARGET) < $(INPUT1) > $(OUT1)
	@echo "Wrote $(OUT1)"

run2: $(TARGET)
	./$(TARGET) < $(INPUT2) > $(OUT2)
	@echo "Wrote $(OUT2)"

clean:
	rm -f $(TARGET) lex.yy.c $(OUT1) $(OUT2) a.out