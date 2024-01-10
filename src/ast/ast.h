#ifndef AST_H
#define AST_H

#include <stddef.h>

struct word
{
    char *value;
    size_t len;
};

struct pipeline
{
    struct word *words;
    size_t len;
};

struct list
{
    struct pipeline my_pipeline;
};

struct ast
{
    struct list my_list;
};

#endif /* ! AST_H */
