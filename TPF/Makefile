CC = gcc
CFLAGS = -Wall
TARGET = TPF

all: $(TARGET)

$(TARGET): lex.yy.c parser.tab.c tabla_simbolos.c main.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c lex.yy.c parser.tab.c tabla_simbolos.c

lex.yy.c: lexer.l parser.tab.h
	flex lexer.l

parser.tab.c parser.tab.h: parser.y
	bison -d parser.y

clean:
	rm -f $(TARGET) lex.yy.c parser.tab.c parser.tab.h