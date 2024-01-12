#ifndef IO_BACKEND_H
#define IO_BACKEND_H

#include <stdio.h>

enum input_source
{
    INPUT_STDIN,
    INPUT_STRING,
    INPUT_FILE
};

#define INPUT_SOURCES ((char const *[]){ "STDIN", "STRING", "FILE" })

struct io_backend
{
    FILE *file;
    int curr_char; // do not use this variable, use io_peek
    enum input_source source;
};

struct io_backend *io_create(enum input_source input_source, const char *data);

void io_free(struct io_backend *io);

/*
 * Returns current character from io
 */
int io_peek(struct io_backend *io);

/*
 * Returns next character from io
    Returns -1 (EOF) if end of file
    Returns 0 if error
 */
int io_pop(struct io_backend *io);

#endif /* ! IO_BACKEND_H */
