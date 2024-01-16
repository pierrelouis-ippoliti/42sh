#include "parser.h"

enum parser_status compound_list(struct lexer **lexer, struct ast_node **ast)
{
    hlog("Calling compound_list rule", 0, NULL);
    pretty_print(*ast);
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    while (token.type == TOKEN_BACKSLASHN)
        token = lexer_pop(*lexer);

    struct ast_node *ast_pipeline = ast_create(NODE_PIPELINE, NULL);
    parser_status = and_or(lexer, &ast_pipeline);

    hlog("Before command parser status", 0, NULL);
    if (parser_status != PARSER_OK)
        return parser_status;
    hlog("After command parser status", 0, NULL);

    ast_add_node(ast, ast_pipeline);
    token = lexer_peek(*lexer);

    pretty_print(*ast);
    while (token.type == TOKEN_SEMICOLON || token.type == TOKEN_BACKSLASHN)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);

        while (token.type == TOKEN_BACKSLASHN)
            token = lexer_pop(*lexer);

        token = lexer_peek(*lexer);
        if (token.type == TOKEN_WORD)
        {
            struct ast_node *ast_pipeline2 =
                ast_create(NODE_PIPELINE, NULL);
            parser_status = and_or(lexer, &ast_pipeline2);
            if (parser_status != PARSER_OK)
                return parser_status;
            ast_add_node(ast, ast_pipeline2);
        }
        token = lexer_peek(*lexer);
    }

    if (token.type == TOKEN_SEMICOLON)
        lexer_pop(*lexer);

    while (token.type == TOKEN_BACKSLASHN)
        lexer_pop(*lexer);

    hlog("Parser OK (compound list)", 0, NULL);
    return PARSER_OK;
}
