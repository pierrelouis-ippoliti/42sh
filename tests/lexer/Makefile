CC ?= gcc
CFLAGS = -std=c99 -Wall -Wextra -Wvla -Werror -pedantic -g

BIN = test
LEXER = ../../src/lexer/apply_redir.o ../../src/lexer/apply_special_character.o ../../src/lexer/apply_word.o ../../src/lexer/check_if_word.o ../../src/lexer/clear_spaces.o ../../src/lexer/evaluate_token_type.o  ../../src/lexer/handle_single_quotes.o  ../../src/lexer/lexer_peek.o ../../src/lexer/lexer_pop.o ../../src/lexer/lexer.o ../../src/lexer/lexer.h ../../src/lexer/pretty_print_token.o ../../src/lexer/update_current_token.o
OBJS = main.o $(LEXER) ../../src/hmap/hmap.o ../../src/io_backend/io_backend.o ../../src/err/err.o ../../src/pretty_printer/pretty_printer.o

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)

clean:
	$(RM) $(BIN) $(OBJS)
