#define _POSIX_C_SOURCE 200809L
#include "io_backend.h"

#include <stdio.h>

char io_pop(struct io_backend *io)
{
    if (!io)
        return 0;
    int c = fgetc(io->file);
    io->curr_char = c;
    return c;
}

char io_peek(struct io_backend *io)
{
    if (!io)
        return 0;
    return io->curr_char;
}

struct io_backend *io_create(enum input_source input_source, const char *data)
{
    struct io_backend *io = malloc(sizeof(struct io_backend));
    io->source = input_source;
    switch (input_source)
    {
    case INPUT_STDIN:
        io->file = stdin;
        break;
    case INPUT_STRING:
        io->file = fmemopen(data, strlen(data), "r");
        if (!io->file)
            herror("TODO"); // TODO CREATE ERR HANDLER
        break;
    case INPUT_FILE:
        io->file = fopen(data, "r");
        if (!io->file)
            herror("TODO"); // TODO CREATE ERR HANDLER
        break;
    }
    io_pop(io);
    return io;
}

void io_free(struct io_backend *io)
{
    if (io->source != INPUT_STDIN)
        fclose(io->file);
    free(io);
}
