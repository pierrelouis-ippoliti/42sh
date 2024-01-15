#include "parser.h"

enum parser_status element(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;
    
    token = lexer_pop(*lexer);
    struct ast_node *ast_word =
        ast_create(convert_node_type(token.type), token.value);
    ast_add_node(ast, ast_word);

    return PARSER_OK;
}
