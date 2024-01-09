#ifndef IO_BACKEND_H
#define IO_BACKEND_H

struct io_backend *create_io(void);

void free_io(struct io_backend *io);

/*
 * Returns current character from io
 */
char io_peek(struct io_backend *io);

/*
 * Returns next character from io
 */
char io_pop(struct io_backend *io);

enum input_source
{
    STDIN,
    STRING,
    FILE_INPUT
};

struct io_backend
{
    FILE *file;
    char curr_char; // do not use this variable, use io_peek
    enum input_source source;
};

#endif
