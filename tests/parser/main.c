#include "../../src/err/err.h"
#include "../../src/lexer/lexer.h"
#include "../../src/parser/parser.h"
#include "../../src/ast/ast.h"
#include "../../src/io_backend/io_backend.h"
#include "../../src/pretty_printer/pretty_printer.h"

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
    // struct io_backend *input = io_create(INPUT_STRING, "cat -e Makefile");
    // struct io_backend *input = io_create(INPUT_STDIN, NULL);
    struct io_backend *input = io_create(INPUT_FILE, "test.sh");
    char b = 0;
    while ((b = io_peek(input)) != EOF)
    {
        hlog("b: %c", ERR_LOG, b);
    }
    /*struct lexer *lexer = lexer_init(input);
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
        hlog("LEXER NULL", ERR_WARN, NULL);*/
    return 0;
}
