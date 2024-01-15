#include "parser.h"

enum parser_status pipeline(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_PIPELINE;

    return command(lexer, ast);
}
