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
    io_create(INPUT_STRING, "echo 456 a 2>lol");
    lexer_init(g_42sh->io);
    if (g_42sh->lexer)
    {
        struct token token = { .type = TOKEN_UNDEFINED, .value = NULL };
        token = lexer_peek(g_42sh->lexer);
        while (token.type != TOKEN_END_OF_INPUT)
        {
            token = lexer_pop(g_42sh->lexer);
            // set LOG_MODE to 3 to pretty print lexer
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
