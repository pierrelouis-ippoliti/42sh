CC ?= gcc
CFLAGS = -std=c99 -Wall -Wextra -Wvla -Werror -pedantic -g

BIN = test
LEXER = ../../src/lexer/liblexer.a
OBJS = main.o $(LEXER) ../../src/hmap/hmap.o ../../src/io_backend/io_backend.o ../../src/err/err.o ../../src/pretty_printer/pretty_printer.o ../../src/lexer/lexer.h

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)

clean:
	$(RM) $(BIN) $(OBJS)
