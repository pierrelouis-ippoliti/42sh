#include "parser.h"

enum parser_status shell_command(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_SHELL_COMMAND;
    
    return rule_if(lexer, ast);
}
