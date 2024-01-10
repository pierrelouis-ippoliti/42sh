#include <stdio.h>
#include <string.h>

#include "io_backend/io_backend.h"

int main(int argc, char **argv)
{
    struct io_backend *io = NULL;
    if (argc == 3)
    {
        if (strcmp(argv[1], "-c") == 0)
            io = io_create(INPUT_STRING, argv[2]);
        else if (strcmp(argv[1], "-e") == 0)
            io = io_create(INPUT_FILE, argv[2]);
        else
            io = io_create(INPUT_STDIN, NULL);
    }
    else
        io = io_create(INPUT_STDIN, NULL);

    io_free(io);
    return (0);
}
