#include "../../src/ast/ast.h"
#include "../../src/err/err.h"
#include "../../src/hmap/hmap.h"
#include "../../src/io_backend/io_backend.h"
#include "../../src/lexer/lexer.h"
#include "../../src/parser/parser.h"
#include "../../src/pretty_printer/pretty_printer.h"

struct shell *g_42sh = NULL;

// PARSER MAIN
int main(void)
{
    g_42sh = malloc(sizeof(struct shell));
    io_create(INPUT_STRING, "if true; then echo a else echo b;");
    lexer_init(g_42sh->io);
    parse(g_42sh->lexer);
    if (!g_42sh->ast)
        hlog("AST NULL", ERR_ERROR, NULL);
    else
    {
        hlog("AST NOT NULL", ERR_LOG, NULL);
        pretty_print(g_42sh->ast);
    }
    free(g_42sh);
    return 0;
}

// LEXER MAIN
/*int main(void)
{
    struct io_backend *input = io_create(INPUT_STRING, "cat -e Makefile");
    struct lexer *lexer = lexer_init(input);
    if (lexer)
    {
        struct token token = { .type = TOKEN_UNDEFINED, .value = NULL };
        token = lexer_peek(lexer);
        int incr = 0;
        while (token.type != TOKEN_END_OF_INPUT && incr != 5)
        {
            token = lexer_pop(lexer);
            token = lexer_peek(lexer);
            incr++;
        }
    }
    else
        hlog("LEXER NULL", ERR_WARN, NULL);
    return 0;
}*/
