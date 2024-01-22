#include "../../src/ast/ast.h"
#include "../../src/err/err.h"
#include "../../src/hmap/hmap.h"
#include "../../src/io_backend/io_backend.h"
#include "../../src/lexer/lexer.h"
#include "../../src/parser/parser.h"
#include "../../src/pretty_printer/pretty_printer.h"
#include "../../src/vector/vector.h"

struct shell *g_42sh = NULL;

int main(int argc, char **argv)
{
    if (argc == 1)
        return 1;
    g_42sh = malloc(sizeof(struct shell));
    g_42sh->hmap = hmap_init();
    // g_42sh->buffer = hcalloc(4096, sizeof(char));
    // g_42sh->buffer_length = 0;
    g_42sh->ionumber = 0;
    g_42sh->vector = vector_init(4096);
    io_create(INPUT_STRING, argv[1]);
    lexer_init(g_42sh->io);
    if (g_42sh->lexer)
    {
        struct token token = { .type = TOKEN_UNDEFINED, .value = NULL };
        token = lexer_peek(g_42sh->lexer);
        while (token.type != TOKEN_EOI)
        {
            token = lexer_pop(g_42sh->lexer);
            pretty_print_token(token);
            token = lexer_peek(g_42sh->lexer);
        }
    }
    else
        hlog("LEXER NULL", ERR_WARN, NULL);
    return 0;
    hmap_destroy();
    free(g_42sh);
    return 0;
}
