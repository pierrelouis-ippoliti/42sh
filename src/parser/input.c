#include "parser.h"

struct ast_node *input(struct lexer **lexer, struct ast_node **ast)
{
    if (!lexer || !(*lexer))
        return parser_exit(PARSER_LEXER_NULL, ast, "line !lexer");
    if (!(*ast))
        return parser_exit(PARSER_AST_NULL, ast, "line !ast");

    (*ast)->type = NODE_INPUT;

    enum parser_status parser_status = PARSER_OK;
    struct token token = lexer_peek(*lexer);

    switch (token.type)
    {
    case TOKEN_END_OF_INPUT:
        token = lexer_pop(*lexer);
        return parser_exit(PARSER_INPUT_EMPTY, ast,
                           "line input TOKEN_END_OF_INPUT");
        break;
    case TOKEN_BACKSLASHN:
        token = lexer_pop(*lexer);
        return parser_exit(PARSER_INPUT_EMPTY, ast,
                           "line input TOKEN_BACKSLASHN");
        break;
    default:
        if (token.type == TOKEN_WORD || token.type == TOKEN_IF
            || token.type == TOKEN_ELSE || token.type == TOKEN_ELIF || TOKEN_NEGATION)
        {
            parser_status = list(lexer, ast);
            if (parser_status != PARSER_OK)
                return parser_exit(parser_status, ast, "line input list");
            token = lexer_peek(*lexer);
            if (token.type != TOKEN_BACKSLASHN
                && token.type != TOKEN_END_OF_INPUT)
                return parser_exit(PARSER_UNEXPECTED_TOKEN, ast, "line other");
            token = lexer_pop(*lexer);
        }
        else
            return parser_exit(PARSER_UNEXPECTED_TOKEN, ast, "line else");
        break;
    }
    return parser_exit(PARSER_OK, ast, "line end");
}
