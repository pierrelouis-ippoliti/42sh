CC ?= gcc
CFLAGS = -std=c99 -Wall -Wextra -Wvla -Werror -pedantic -fsanitize=address

HMAP_PATH = ../../src/hmap

BIN = test
OBJS = $(HMAP_PATH)/hmap.o  main.o

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)

clean:
	$(RM) $(BIN) $(OBJS)
