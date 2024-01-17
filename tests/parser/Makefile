CC ?= gcc
CFLAGS = -std=c99 -Wall -Wextra -Wvla -Werror -pedantic -g

PREFIX = ../../src/parser
BIN = test
LEXER = ../../src/lexer/apply_redir.o ../../src/lexer/apply_special_character.o ../../src/lexer/apply_word.o ../../src/lexer/check_if_word.o ../../src/lexer/clear_spaces.o ../../src/lexer/evaluate_token_type.o  ../../src/lexer/handle_single_quotes.o  ../../src/lexer/lexer_peek.o ../../src/lexer/lexer_pop.o ../../src/lexer/lexer.o ../../src/lexer/lexer.h ../../src/lexer/pretty_print_token.o ../../src/lexer/update_current_token.o
GRAMMAR = $(PREFIX)/and_or.o $(PREFIX)/command.o $(PREFIX)/compound_list.o $(PREFIX)/element.o $(PREFIX)/else_clause.o $(PREFIX)/input.o $(PREFIX)/list.o $(PREFIX)/pipeline.o $(PREFIX)/prefix.o $(PREFIX)/redirection.o $(PREFIX)/rule_if.o $(PREFIX)/shell_command.o $(PREFIX)/simple_command.o
OBJS = $(LEXER) $(GRAMMAR) ../../src/parser/parser.o ../../src/hmap/hmap.o ../../src/io_backend/io_backend.o ../../src/err/err.o ../../src/ast/ast.o ../../src/pretty_printer/pretty_printer.o main.o

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)

clean:
	$(RM) $(BIN) $(OBJS)
