CC ?= gcc
CFLAGS = -std=c99 -Wall -Wextra -Wvla -Werror -pedantic -g

BIN = test
OBJS = ../../src/parser/grammar.o ../../src/parser/parser.o ../../src/lexer/lexer.o ../../src/io_backend/io_backend.o ../../src/err/err.o ../../src/ast/ast.o ../../src/pretty_printer/pretty_printer.o main.o

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)

clean:
	$(RM) $(BIN) $(OBJS)
