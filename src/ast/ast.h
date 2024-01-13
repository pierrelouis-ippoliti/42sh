#ifndef AST_H
#define AST_H

#include <stddef.h>

#include "../lexer/lexer.h"

enum node_type
{
    NODE_ROOT,
    NODE_INPUT,
    NODE_LIST,
    NODE_RULE_IF,
    NODE_AND_OR,
    NODE_PIPELINE,
    NODE_COMMAND,
    NODE_SIMPLE_COMMAND,
    NODE_SHELL_COMMAND,

    NODE_IF,
    NODE_THEN,
    NODE_ELSE,
    NODE_ELIF,
    NODE_FI,
    NODE_SEMICOLON,
    NODE_BACKSLASHN,
    NODE_END_OF_INPUT,
    NODE_WORD
};

struct ast_node
{
    enum node_type type;
    void *value;
    struct ast_node **children;
    size_t children_count;
};

struct ast_node *ast_create(enum node_type type, void *value);
void ast_add_node(struct ast_node **parent, struct ast_node *child);
void ast_add(struct ast_node *parent, void *child);
void ast_free(struct ast_node *node);
void ast_destroy(struct ast_node **node);

#endif /* ! AST_H */
