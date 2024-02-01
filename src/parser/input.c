#include "parser.h"

struct ast_node *input(struct lexer **lexer, struct ast_node **ast)
{
    //    hlog("PASS INPUT", ERR_LOG, NULL);
    if (!lexer || !(*lexer))
        return parser_exit(PARSER_LEXER_NULL, ast, "line !lexer");
    if (!(*ast))
        return parser_exit(PARSER_AST_NULL, ast, "line !ast");

    (*ast)->type = NODE_INPUT;

    enum parser_status parser_status = PARSER_OK;
    struct token token = lexer_peek(*lexer);
    switch (token.type)
    {
    case TOKEN_EOI:
        token = lexer_pop(*lexer);
        return parser_exit(PARSER_INPUT_EMPTY, ast, "line input TOKEN_EOI");
        break;
    case TOKEN_NEWLINE:
        token = lexer_pop(*lexer);
        return parser_exit(PARSER_INPUT_EMPTY, ast, "line input TOKEN_NEWLINE");
        break;
    default:
        if (token.type == TOKEN_WORD)
        {
            parser_status = list(lexer, ast);
            if (parser_status != PARSER_OK)
                return parser_exit(parser_status, ast, "line input list");
            token = lexer_peek(*lexer);
            hlog("TOKEN VALUE: %s", ERR_LOG, TOKENS[token.type]);
            if (token.type != TOKEN_NEWLINE && token.type != TOKEN_EOI)
                return parser_exit(PARSER_UNEXPECTED_TOKEN, ast, "line other");
        }
        else
            return parser_exit(PARSER_UNEXPECTED_TOKEN, ast, "line else");
        break;
    }
    return parser_exit(PARSER_OK, ast, "line end");
}
