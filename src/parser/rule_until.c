#include "parser.h"

enum parser_status __rule_until(struct lexer **lexer, struct ast_node **ast)
{
    enum parser_status parser_status = PARSER_OK;
    struct ast_node *ast_until = ast_create(NODE_UNTIL, NULL);
    ast_add_node(ast, ast_until);

    struct ast_node *ast_compound_list_first =
        ast_create(NODE_COMPOUND_LIST, NULL);
    parser_status = compound_list(lexer, &ast_compound_list_first);
    if (parser_status != PARSER_OK)
    {
        return parser_status;
    }
    ast_add_node(ast, ast_compound_list_first);
    return parser_status;
}

enum parser_status rule_until(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
    {
        return PARSER_LEXER_NULL;
    }
    if (!(*ast))
    {
        return PARSER_AST_NULL;
    }

    (*ast)->type = NODE_RULE_UNTIL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if ((token.type == TOKEN_WORD && strcmp(token.value, "until"))
        || token.type != TOKEN_WORD)
    {
        return PARSER_UNEXPECTED_TOKEN;
    }
    token = lexer_pop(*lexer);

    parser_status = __rule_until(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);
    if ((token.type == TOKEN_WORD && strcmp(token.value, "do"))
        || token.type != TOKEN_WORD)
    {
        return PARSER_UNEXPECTED_TOKEN;
    }
    token = lexer_pop(*lexer);

    struct ast_node *ast_do = ast_create(NODE_DO, NULL);
    ast_add_node(ast, ast_do);

    struct ast_node *ast_compound_list_second =
        ast_create(NODE_COMPOUND_LIST, NULL);
    parser_status = compound_list(lexer, &ast_compound_list_second);
    if (parser_status != PARSER_OK)
    {
        return parser_status;
    }
    ast_add_node(ast, ast_compound_list_second);

    token = lexer_peek(*lexer);
    if ((token.type == TOKEN_WORD && strcmp(token.value, "done"))
        || token.type != TOKEN_WORD)
    {
        return PARSER_UNEXPECTED_TOKEN;
    }
    token = lexer_pop(*lexer);
    struct ast_node *ast_done = ast_create(NODE_DONE, NULL);
    ast_add_node(ast, ast_done);
    return PARSER_OK;
}
