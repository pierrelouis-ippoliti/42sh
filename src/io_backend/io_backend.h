#ifndef IO_BACKEND_H
#define IO_BACKEND_H

enum input_source
{
    STDIN,
    STRING,
    FILE_INPUT
};

struct io_backend
{
    char *str;
    size_t len;
    enum input_source source;
};

#endif
