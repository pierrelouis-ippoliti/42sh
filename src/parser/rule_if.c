#include "parser.h"

enum parser_status rule_if(struct lexer **lexer, struct ast_node **ast)
{
//    hlog("Calling rule if", 0, NULL);
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_RULE_IF;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_IF)
        return PARSER_UNEXPECTED_TOKEN;

    token = lexer_pop(*lexer);
    struct ast_node *ast_if = ast_create(NODE_IF, NULL);
    ast_add_node(ast, ast_if);

    parser_status = compound_list(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);
    if (token.type != TOKEN_THEN)
        return PARSER_UNEXPECTED_TOKEN;

    token = lexer_pop(*lexer);
    struct ast_node *ast_then = ast_create(NODE_THEN, NULL);
    ast_add_node(ast, ast_then);

    parser_status = compound_list(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);
    if (token.type == TOKEN_ELSE || token.type == TOKEN_ELIF)
    {
        parser_status = else_clause(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
    }
    token = lexer_peek(*lexer);
    if (token.type == TOKEN_FI)
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_fi = ast_create(NODE_FI, NULL);
        ast_add_node(ast, ast_fi);

        return PARSER_OK;
    }
    else
        return PARSER_UNEXPECTED_TOKEN;
}
