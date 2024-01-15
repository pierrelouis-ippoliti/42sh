CC ?= gcc
CFLAGS = -std=c99 -Wall -Wextra -Wvla -Werror -pedantic -g

PREFIX = ../../src/parser
BIN = test
GRAMMAR = $(PREFIX)/and_or.o $(PREFIX)/command.o $(PREFIX)/compound_list.o $(PREFIX)/element.o $(PREFIX)/else_clause.o $(PREFIX)/input.o $(PREFIX)/list.o $(PREFIX)/pipeline.o $(PREFIX)/prefix.o $(PREFIX)/redirection.o $(PREFIX)/rule_if.o $(PREFIX)/shell_command.o $(PREFIX)/simple_command.o
OBJS = $(GRAMMAR) ../../src/parser/parser.o ../../src/lexer/lexer.o ../../src/hmap/hmap.o ../../src/io_backend/io_backend.o ../../src/err/err.o ../../src/ast/ast.o ../../src/pretty_printer/pretty_printer.o main.o

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)

clean:
	$(RM) $(BIN) $(OBJS)
