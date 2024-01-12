#include "err.h"
#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "io_backend.h"
#include "pretty_printer.h"

// PARSER MAIN
/*int main(void)
{
    struct io_backend *input = io_create(INPUT_STRING, "cat -e Makefil");
    struct lexer *lexer = lexer_init(input);
    struct ast_node *ast = parse(lexer);
    if (!ast)
        hlog("AST NULL", ERR_ERROR, NULL);
    else
    {
        hlog("AST NOT NULL", ERR_LOG, NULL);
        pretty_print(ast);
    }
    return 0;
}*/

// LEXER MAIN
int main(void)
{
    struct io_backend *input = io_create(INPUT_STRING, "cat -e Makefile");
    /*int d = 0;
    while ((d = io_peek(input)) != EOF)
    {
        hlog("%d %d", ERR_LOG, d, io_pop(input));
    }*/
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
}
