#include "parser.h"

enum parser_status __else_clause(struct lexer **lexer, struct ast_node **ast)
{
    enum parser_status parser_status = PARSER_OK;
    struct token token = lexer_pop(*lexer);
    struct ast_node *ast_elif = ast_create(NODE_ELIF, NULL);
    ast_add_node(ast, ast_elif);

    struct ast_node *ast_compound_list_first =
        ast_create(NODE_COMPOUND_LIST, NULL);
    parser_status = compound_list(lexer, &ast_compound_list_first);
    if (parser_status != PARSER_OK)
        return parser_status;
    ast_add_node(ast, ast_compound_list_first);

    token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD && strcmp(token.value, "then"))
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

    token = lexer_peek(*lexer);
    if ((token.type == TOKEN_WORD && !strcmp(token.value, "else"))
        || (token.type == TOKEN_WORD && !strcmp(token.value, "elif")))
        return else_clause(lexer, ast);
    return PARSER_OK;
}

enum parser_status else_clause(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD && !strcmp(token.value, "else"))
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_else = ast_create(NODE_ELSE, NULL);
        ast_add_node(ast, ast_else);

        struct ast_node *ast_compound_list =
            ast_create(NODE_COMPOUND_LIST, NULL);
        parser_status = compound_list(lexer, &ast_compound_list);
        if (parser_status != PARSER_OK)
            return parser_status;
        ast_add_node(ast, ast_compound_list);

        return PARSER_OK;
    }
    else if (token.type == TOKEN_WORD && !strcmp(token.value, "elif"))
    {
        return __else_clause(lexer, ast);
    }
    return PARSER_UNEXPECTED_TOKEN;
}
