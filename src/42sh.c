#include <stdio.h>
#include <string.h>

#include "err/err.h"
#include "io_backend/io_backend.h"

int main(int argc, char **argv)
{
    struct io_backend *io = NULL;
    if (argc >= 3 && strcmp(argv[1], "-c") == 0)
    {
        io = io_create(INPUT_STRING, argv[2]);
    }
    else if (argc == 2)
        io = io_create(INPUT_FILE, argv[1]);
    else
        io = io_create(INPUT_STDIN, NULL);

    hlog("Reading input from %s", ERR_LOG, INPUT_SOURCES[io->source]);

    io_free(io);
    return (0);
}
