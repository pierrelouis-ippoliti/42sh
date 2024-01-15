#include "../../src/ast/ast.h"
#include "../../src/err/err.h"
#include "../../src/hmap/hmap.h"
#include "../../src/io_backend/io_backend.h"
#include "../../src/lexer/lexer.h"
#include "../../src/parser/parser.h"
#include "../../src/pretty_printer/pretty_printer.h"

struct shell *g_42sh = NULL;

int main(void)
{
    g_42sh = malloc(sizeof(struct shell));
    g_42sh->hmap = hmap_init();
    io_create(INPUT_STRING, "echo salut lol 2>lol");
    lexer_init(g_42sh->io);
    parse(g_42sh->lexer);
    if (!(g_42sh->ast))
        hlog("AST NULL", ERR_ERROR, NULL);
    else
    {
        hlog("AST NOT NULL", ERR_LOG, NULL);
        pretty_print(g_42sh->ast);
    }
    hmap_destroy();
    free(g_42sh);
    return 0;
}
