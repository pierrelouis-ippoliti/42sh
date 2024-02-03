#include "parser.h"

enum parser_status __rule_if(struct lexer **lexer, struct ast_node **ast)
{
    struct token token = lexer_peek(*lexer);
    enum parser_status parser_status = PARSER_OK;
    struct ast_node *ast_compound_list_first =
        ast_create(NODE_COMPOUND_LIST, NULL);
    parser_status = compound_list(lexer, &ast_compound_list_first);
    if (parser_status != PARSER_OK)
        return parser_status;
    ast_add_node(ast, ast_compound_list_first);

    token = lexer_peek(*lexer);
    if ((token.type == TOKEN_WORD && strcmp(token.value, "then"))
        || token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;
    token = lexer_pop(*lexer);

    struct ast_node *ast_then = ast_create(NODE_THEN, NULL);
    ast_add_node(ast, ast_then);

    struct ast_node *ast_compound_list_second =
        ast_create(NODE_COMPOUND_LIST, NULL);
    parser_status = compound_list(lexer, &ast_compound_list_second);
    if (parser_status != PARSER_OK)
        return parser_status;
    ast_add_node(ast, ast_compound_list_second);
    return parser_status;
}

enum parser_status rule_if_inside(struct lexer **lexer, struct ast_node **ast)
{
    enum parser_status parser_status = PARSER_OK;
    struct token token = lexer_pop(*lexer);
    struct ast_node *ast_then = ast_create(NODE_THEN, NULL);
    ast_add_node(ast, ast_then);
    parser_status = compound_list(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD
        && (!strcmp(token.value, "else") || !strcmp(token.value, "elif")))
    {
        parser_status = else_clause(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
    }
    token = lexer_peek(*lexer);
    return parser_status;
}

enum parser_status rule_if(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_RULE_IF;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if ((token.type == TOKEN_WORD && strcmp(token.value, "if"))
        || token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;
    token = lexer_pop(*lexer);

    struct ast_node *ast_if = ast_create(NODE_IF, NULL);
    ast_add_node(ast, ast_if);

    parser_status = __rule_if(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD
        && (!strcmp(token.value, "else") || !strcmp(token.value, "elif")))
    {
        parser_status = else_clause(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
    }
    token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD && !strcmp(token.value, "fi"))
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_fi = ast_create(NODE_FI, NULL);
        ast_add_node(ast, ast_fi);

        return PARSER_OK;
    }
    else
        return PARSER_UNEXPECTED_TOKEN;
}
