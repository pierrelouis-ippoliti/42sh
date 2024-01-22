CC ?= gcc
CFLAGS = -std=c99 -Wall -Wextra -Wvla -Werror -pedantic -g

BIN = test
LEXER = ../../src/lexer/lexer_peek.o ../../src/lexer/lexer_pop.o ../../src/lexer/lexer.o ../../src/lexer/categorize_token.o ../../src/lexer/token_recognition.o ../../src/vector/vector_init.o ../../src/vector/vector_append.o ../../src/vector/vector_reset.o ../../src/vector/vector_resize.o ../../src/vector/vector_print.o
OBJS = main.o $(LEXER) ../../src/hmap/hmap.o ../../src/io_backend/io_backend.o ../../src/err/err.o ../../src/pretty_printer/pretty_printer.o

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)

clean:
	$(RM) $(BIN) $(OBJS)
