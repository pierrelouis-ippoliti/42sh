#include "parser.h"

enum parser_status prefix(struct lexer **lexer, struct ast_node **ast,
                          struct token *first_word)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    struct token token = lexer_peek(*lexer);
    if (first_word)
        token = *first_word;
    enum parser_status status = PARSER_OK;
    if (token.type == TOKEN_IONUMBER
        || convert_redir_type(token.type) != REDIR_ERROR)
    {
        if (!first_word)
            token = lexer_pop(*lexer);
        status = redirection(lexer, ast);
    }
    else
        return PARSER_UNEXPECTED_TOKEN;
    return status;
}
