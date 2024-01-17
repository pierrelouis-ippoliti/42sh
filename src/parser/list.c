#include "parser.h"

enum parser_status list(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_LIST;

    enum parser_status parser_status = PARSER_OK;

    parser_status = and_or(lexer, ast);
    if (parser_status != PARSER_OK)
    {
        hlog("error from: %s", ERR_LOG, "first and_or");
        return parser_status;
    }
    struct token token = lexer_peek(*lexer);

    while (token.type == TOKEN_SEMICOLON)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
        if (token.type == TOKEN_WORD || token.type == TOKEN_NEGATION)
        {
            if ((*ast)->type == NODE_PIPELINE || (*ast)->type == NODE_NEGATION)
            {
                struct ast_node *ast_list = ast_create(NODE_LIST, NULL);
                ast_add_node(&ast_list, *ast);
                *ast = ast_list;
            }

            struct ast_node *ast_and_or = ast_create(NODE_AND_OR, NULL);
            parser_status = and_or(lexer, &ast_and_or);
            if (parser_status != PARSER_OK)
            {
                hlog("error from: %s", ERR_LOG, "second and_or");
                return parser_status;
            }

            ast_add_node(ast, ast_and_or);
        }
        token = lexer_peek(*lexer);
    }
    if (token.type == TOKEN_ERROR)
    {
        hlog("error from: %s", ERR_LOG, "token_error");
        return PARSER_UNEXPECTED_TOKEN;
    }
    return PARSER_OK;
}
