#include "parser.h"

enum parser_status redirection(struct lexer **lexer, struct ast_node **ast)
{
    if ((*lexer)->curr_token.type == 0)
    {
        if ((*ast)->children_count != 0)
            return PARSER_OK;
        return PARSER_OK;
    }
    return PARSER_OK;
}
