CC ?= gcc
CFLAGS = -std=c99 -Wall -Wextra -Wvla -Werror -pedantic -fsanitize=address -g

PREFIX = ../../src/parser
BIN = test
LEXER =   ../../src/lexer/lexer_peek.o ../../src/lexer/lexer_pop.o ../../src/lexer/lexer.o ../../src/lexer/token_recognition.o ../../src/lexer/categorize_token.o
GRAMMAR = $(PREFIX)/and_or.o $(PREFIX)/command.o $(PREFIX)/compound_list.o $(PREFIX)/element.o $(PREFIX)/else_clause.o $(PREFIX)/input.o $(PREFIX)/list.o $(PREFIX)/pipeline.o $(PREFIX)/prefix.o $(PREFIX)/redirection.o $(PREFIX)/rule_if.o $(PREFIX)/shell_command.o $(PREFIX)/simple_command.o $(PREFIX)/rule_while.o  $(PREFIX)/rule_until.o $(PREFIX)/rule_for.o 
OBJS = $(LEXER) $(GRAMMAR) ../../src/parser/parser.o ../../src/hmap/hmap.o ../../src/expand/expand_dollar.o ../../src/expand/expand_dollar_acc.o ../../src/expand/expand.o ../../src/expand/expand_sq.o ../../src/expand/expand_dq.o ../../src/io_backend/io_backend.o ../../src/err/err.o ../../src/ast/ast.o ../../src/pretty_printer/pretty_printer.o ../../src/vector/vector_init.o ../../src/vector/vector_print.o ../../src/vector/vector_append.o ../../src/vector/vector_resize.o ../../src/vector/vector_reset.o ../../src/parser/funcdec.o main.o

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)

clean:
	$(RM) $(BIN) $(OBJS)
