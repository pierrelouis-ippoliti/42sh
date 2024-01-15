#include "parser.h"

enum parser_status compound_list(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    while (token.type == TOKEN_BACKSLASHN)
        token = lexer_pop(*lexer);

    struct ast_node *ast_simple_command = ast_create(NODE_SIMPLE_COMMAND, NULL);
    parser_status = and_or(lexer, &ast_simple_command);

    if (parser_status != PARSER_OK)
        return parser_status;

    ast_add_node(ast, ast_simple_command);
    token = lexer_peek(*lexer);

    while (token.type == TOKEN_SEMICOLON || token.type == TOKEN_BACKSLASHN)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);

        while (token.type == TOKEN_BACKSLASHN)
            token = lexer_pop(*lexer);

        token = lexer_peek(*lexer);
        if (token.type == TOKEN_WORD)
        {
            struct ast_node *ast_simple_command2 =
                ast_create(NODE_SIMPLE_COMMAND, NULL);
            parser_status = and_or(lexer, &ast_simple_command2);
            if (parser_status != PARSER_OK)
                return parser_status;
            ast_add_node(ast, ast_simple_command2);
        }
        token = lexer_peek(*lexer);
    }

    if (token.type == TOKEN_SEMICOLON)
        lexer_pop(*lexer);

    while (token.type == TOKEN_BACKSLASHN)
        lexer_pop(*lexer);

    return PARSER_OK;
}
