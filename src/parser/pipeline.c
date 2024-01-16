#include "parser.h"

enum parser_status pipeline(struct lexer **lexer, struct ast_node **ast)
{
//    hlog("Calling pipeline rule", 0, NULL);
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    while (token.type == TOKEN_BACKSLASHN)
        token = lexer_pop(*lexer);

    struct ast_node *ast_simple_command = ast_create(NODE_SIMPLE_COMMAND, NULL);
    parser_status = command(lexer, &ast_simple_command);

//    hlog("Before command parser status", 0, NULL);
    if (parser_status != PARSER_OK)
        return parser_status;
//    hlog("After command parser status", 0, NULL);

    ast_add_node(ast, ast_simple_command);
    token = lexer_peek(*lexer);

//    hlog("Token type: %d", 0, token, NULL);
    while (token.type == TOKEN_PIPE)
    {
//        hlog("Entering loop\n", 0, NULL);
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);

        while (token.type == TOKEN_BACKSLASHN)
            token = lexer_pop(*lexer);

        token = lexer_peek(*lexer);
        if (token.type == TOKEN_WORD)
        {
            struct ast_node *ast_simple_command2 = ast_create(NODE_SIMPLE_COMMAND, NULL);
            parser_status = command(lexer, &ast_simple_command2);
            if (parser_status != PARSER_OK)
                return (parser_status);
            ast_add_node(ast, ast_simple_command2);
        }
        else
            return PARSER_UNEXPECTED_TOKEN;
        token = lexer_peek(*lexer);
    }
    (*ast)->type = NODE_PIPELINE;

    while (token.type == TOKEN_BACKSLASHN)
        lexer_pop(*lexer);

//    hlog("Parser OK", 0, NULL);
    return PARSER_OK;
}
