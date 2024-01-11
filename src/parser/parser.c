#include "parser.h"
#include "../err/err.h"

struct ast_node *parser_exit(enum parser_status parser_status, struct lexer **lexer, struct ast_node **ast)
{
    if (parser_status == PARSER_OK)
    {
        lexer_free(*lexer);
        return *ast;
    }
    else
    {
        if (*lexer)
            lexer_free(*lexer);
        /*if (*ast)
            ast_free(*ast);*/
        return NULL;
    }
}

struct ast_node *parse(struct lexer *lexer)
{
    if (!lexer)
    {
        hlog("lexer null in parse() in parser.c", ERR_LOG, NULL);
        return NULL;
    }
    struct token token = { .type = TOKEN_UNDEFINED, .value = NULL };
    struct ast_node *root = ast_create(token);
    return input(&lexer, &root);
}
