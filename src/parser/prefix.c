#include "parser.h"

enum parser_status prefix(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    struct token token = lexer_peek(*lexer);
    enum parser_status status = PARSER_OK;
    if (token.type == TOKEN_IONUMBER
        || convert_redir_type(token.type) != REDIR_ERROR)
    {
        token = lexer_pop(*lexer);
        status = redirection(lexer, ast);
    }
    else
        return PARSER_UNEXPECTED_TOKEN;
    return status;
}
