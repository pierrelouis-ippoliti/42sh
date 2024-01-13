#include "../../src/ast/ast.h"
#include "../../src/err/err.h"
#include "../../src/hmap/hmap.h"
#include "../../src/io_backend/io_backend.h"
#include "../../src/lexer/lexer.h"
#include "../../src/parser/parser.h"
#include "../../src/pretty_printer/pretty_printer.h"

hshell *g_42sh = NULL;

// PARSER MAIN
int main(void)
{
    g_42sh = malloc(sizeof(hshell));
    struct io_backend *input = io_create(
        INPUT_STRING,
        "if true \n false \n then \n echo toto \n else \n echo tata \n fi");
    struct lexer *lexer = lexer_init(input);
    struct ast_node *ast = parse(lexer);
    if (!ast)
        hlog("AST NULL", ERR_ERROR, NULL);
    else
    {
        hlog("AST NOT NULL", ERR_LOG, NULL);
        pretty_print(ast);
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
