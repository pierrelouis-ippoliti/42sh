#include "parser.h"

enum parser_status __rule_for(struct lexer **lexer, struct ast_node **ast)
{
    enum parser_status parser_status = PARSER_OK;
    struct token token = lexer_peek(*lexer);
    if ((token.type == TOKEN_WORD && strcmp(token.value, "for"))
        || token.type != TOKEN_WORD)
    {
        return PARSER_UNEXPECTED_TOKEN;
    }
    token = lexer_pop(*lexer);
    struct ast_node *ast_for = ast_create(NODE_FOR, NULL);
    ast_add_node(ast, ast_for);

    struct ast_node *ast_compound_list_first =
        ast_create(NODE_COMPOUND_LIST, NULL);
    parser_status = compound_list(lexer, &ast_compound_list_first);
    if (parser_status != PARSER_OK)
    {
        return parser_status;
    }
    ast_add_node(ast, ast_compound_list_first);

    token = lexer_peek(*lexer);
    if (token.type == TOKEN_SEMI)
    {
        lexer_pop(*lexer);
    }
    token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD && strcmp(token.value, "in") == 0)
    {
        lexer_pop(*lexer);
        struct ast_node *ast_in = ast_create(NODE_IN, NULL);
        ast_add_node(ast, ast_in);

        parser_status = compound_list(lexer, ast);
        if (parser_status != PARSER_OK)
        {
            return parser_status;
        }

        token = lexer_peek(*lexer);
        if (token.type != TOKEN_SEMI && token.type != TOKEN_NEWLINE)
        {
            return PARSER_UNEXPECTED_TOKEN;
        }
        lexer_pop(*lexer);
    }
    return PARSER_OK;
}

enum parser_status rule_for(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_RULE_FOR;

    enum parser_status parser_status = __rule_for(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    struct token token = lexer_peek(*lexer);
    if ((token.type == TOKEN_WORD && strcmp(token.value, "do"))
        || token.type != TOKEN_WORD)
    {
        return PARSER_UNEXPECTED_TOKEN;
    }
    lexer_pop(*lexer);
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
    lexer_pop(*lexer);
    struct ast_node *ast_done = ast_create(NODE_DONE, NULL);
    ast_add_node(ast, ast_done);
    return parser_status;
}
