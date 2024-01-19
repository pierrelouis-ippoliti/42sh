#include "parser.h"

enum parser_status and_or(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status status = PARSER_OK;
    status = pipeline(lexer, ast);
    struct token token = lexer_peek(*lexer);
    while (status == PARSER_OK
           && (token.type == TOKEN_OR_IF || token.type == TOKEN_AND_IF))
    {
        short *i = hmalloc(sizeof(short));
        if (token.type == TOKEN_OR_IF)
            *i = 1;
        else
            *i = 0;
        struct ast_node *child = ast_create(NODE_AND_OR, i);
        ast_add_node(ast, child);
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
        while (token.type == TOKEN_NEWLINE)
        {
            token = lexer_peek(*lexer);
            token = lexer_pop(*lexer);
        }
        status = pipeline(lexer, ast);
        token = lexer_peek(*lexer);
        if (status != PARSER_OK)
            return status;
    }
    return status;
}
