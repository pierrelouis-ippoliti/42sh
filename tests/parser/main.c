#include "../../src/ast/ast.h"
#include "../../src/err/err.h"
#include "../../src/expand/expand.h"
#include "../../src/hmap/hmap.h"
#include "../../src/io_backend/io_backend.h"
#include "../../src/lexer/lexer.h"
#include "../../src/parser/parser.h"
#include "../../src/pretty_printer/pretty_printer.h"

struct shell *g_42sh = NULL;

int main(int argc, char **argv)
{
    if (argc == 1)
        return 1;
    g_42sh = malloc(sizeof(struct shell));
    g_42sh->hmap = hmap_init();
    g_42sh->buffer = hcalloc(4096, sizeof(char));
	g_42sh->assignment = NULL;
    g_42sh->ionumber = 0;
    g_42sh->buffer_length = 0;
    io_create(INPUT_STRING, argv[1]);
    lexer_init(g_42sh->io);
    parse(g_42sh->lexer);
    if (!(g_42sh->ast))
        hlog("AST NULL", ERR_ERROR, NULL);
    else
    {
        pretty_print(g_42sh->ast);
        expand(g_42sh->ast);
        pretty_print(g_42sh->ast);
		pretty_print_list(g_42sh->assignment);
    }
    hmap_destroy();
    free(g_42sh);
    return 0;
}
