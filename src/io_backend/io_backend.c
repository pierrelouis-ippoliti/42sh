#define _POSIX_C_SOURCE 200809L
#include "io_backend.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../main/shell.h"

int io_pop(struct io_backend *io)
{
    if (!io)
        return 0;
    if (!io->file)
        return 0;
    if (!io->curr_char)
        io_peek(io);
    int c = io->curr_char;
    io->curr_char = 0;
    return c;
}

int io_peek(struct io_backend *io)
{
    if (!io)
        return 0;
    if (!io->curr_char)
    {
        int c = fgetc(io->file);
        io->curr_char = c;
    }
    // hlog("CHAR: %d, %c", ERR_WARN, io->curr_char, io->curr_char);
    return io->curr_char;
}

struct io_backend *io_create(enum input_source input_source, const char *data)
{
    struct io_backend *io = malloc(sizeof(struct io_backend));
    io->source = input_source;
    io->curr_char = 0;
    switch (input_source)
    {
    case INPUT_STDIN:
        io->file = stdin;
        break;
    case INPUT_STRING:
        io->file = fmemopen((char *)data, strlen(data), "r");
        if (!io->file)
            hlog("Cannot fmemopen", ERR_ERROR, NULL);
        break;
    case INPUT_FILE:
        io->file = fopen(data, "r");
        if (!io->file)
        {
            hlog("Cannot fopen '%s', changing to STDIN input", ERR_WARN, data, NULL);
            io->source = INPUT_STDIN;
        }
        break;
    default:
        io->file = NULL;
        hlog("default switch no input :(", ERR_LOG, NULL);
        break;
    }
    g_42sh->io = io;
    return io;
}

void io_free(struct io_backend *io)
{
    if (!io)
        return;
    if (io->source != INPUT_STDIN && io->file)
        fclose(io->file);
    free(io);
}
