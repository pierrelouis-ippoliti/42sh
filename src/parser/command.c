#include "parser.h"

enum parser_status command(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_COMMAND;

    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_ERROR || token.type == TOKEN_END_OF_INPUT)
        return PARSER_UNEXPECTED_TOKEN;
    else if (token.type == TOKEN_IF)
        return shell_command(lexer, ast);
    else
        return simple_command(lexer, ast);
}
