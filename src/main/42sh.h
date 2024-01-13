#ifndef QUARANTEDEUXSH_H
#define QUARANTEDEUXSH_H

#include "../builtins/builtins.h"
#include "../err/err.h"
#include "../exec/exec.h"
#include "../hmap/hmap.h"
#include "../io_backend/io_backend.h"
#include "../parser/parser.h"
#include "../pretty_printer/pretty_printer.h"

struct shell
{
    struct hmap *hmap;
    struct io_backend *io;
    struct lexer *lexer;
    struct ast_node *ast;
};

extern struct shell *g_42sh;

#endif /* QUARANTEDEUXSH_H */
