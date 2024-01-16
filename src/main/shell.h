#ifndef SHELL_H
#define SHELL_H

#include "../hmap/hmap.h"
#include "../io_backend/io_backend.h"
#include "../lexer/lexer.h"
#include "../ast/ast.h"

struct shell
{
    struct hmap *hmap;
    struct io_backend *io;
    struct lexer *lexer;
    struct ast_node *ast;
    char *buffer;
    size_t buffer_length;
    int ionumber;
};

extern struct shell *g_42sh;

#endif /* SHELL_H */
