#include "ast.h"

#include <stdio.h>
#include <stdlib.h>

#include "../lexer/lexer.h"

struct ast_node *ast_create(enum node_type type, void *value)
{
    struct ast_node *node = malloc(sizeof(struct ast_node));
    node->type = type;
    node->value = value;
    node->children = NULL;
    node->children_count = 0;
    return node;
}

void ast_add_node(struct ast_node **parent, struct ast_node *child)
{
    (*parent)->children_count++;
    (*parent)->children =
        realloc((*parent)->children,
                (*parent)->children_count * sizeof(struct ast_node *));
    (*parent)->children[(*parent)->children_count - 1] = child;
}

void ast_free(struct ast_node *node)
{
    if (node == NULL)
        return;

    for (size_t i = 0; i < node->children_count; i++)
        ast_free(node->children[i]);

    free(node->children);
    free(node->value);
    free(node);
}

void ast_destroy(struct ast_node **node)
{
    if (*node == NULL)
        return;
    ast_free(*node);
    *node = NULL;
}
