#ifndef AST_H
#define AST_H

#include <stddef.h>

enum node_type
{
    NODE_PIPELINE,
    NODE_IF,
    NODE_ELIF,
    NODE_ELSE,
    NODE_FI,
    NODE_SEMICOLON,
    NODE_BACKSLASHN,
    NODE_WORD,
    NODE_ERROR,
    NODE_UNDEFINED
};

struct ast_node
{
    enum node_type type;
    void *value;
    struct ast_node **children;
    size_t children_count;
};

#endif
