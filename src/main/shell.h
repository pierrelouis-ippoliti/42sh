#ifndef SHELL_H
#define SHELL_H

#include "../ast/ast.h"
#include "../hmap/hmap.h"
#include "../io_backend/io_backend.h"
#include "../lexer/lexer.h"

struct assignment
{
    char *name;
    char *value;
    struct assignment *next;
};

struct shell
{
    struct hmap *hmap;
    struct io_backend *io;
    struct lexer *lexer;
    struct ast_node *ast;

    struct vector *vector;

    /*char *buffer;
    size_t buffer_length;*/

    int ionumber;
    int prettyprinter;
	struct assignment *assignment;
};

extern struct shell *g_42sh;

#endif /* SHELL_H */
