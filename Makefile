CC = gcc
CFLAGS = -Wall -Wextra

all: lex_analyzer

lex_analyzer: main.o lex.o
	$(CC) $(CFLAGS) main.o lex.o -o lex_analyzer

main.o: main.c lex.h
	$(CC) $(CFLAGS) -c main.c

lex.o: lex.c lex.h
	$(CC) $(CFLAGS) -c lex.c

clean:
	rm -f *.o lex_analyzer
