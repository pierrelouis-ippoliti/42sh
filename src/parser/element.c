#include "parser.h"

enum parser_status element(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status status = PARSER_OK;
    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD)
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_word = ast_create(NODE_WORD, token.value);
        ast_add_node(ast, ast_word);
    }
    else if (token.type == TOKEN_IONUMBER
             || convert_redir_type(token.type) != REDIR_ERROR)
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_redir = ast_create(NODE_REDIRECTION, token.value);
        ast_add_node(ast, ast_redir);
        status = redirection(lexer, &ast_redir);
    }
    else
    {
        hlog("error from end element %s", ERR_LOG, TOKENS[token.type]);
        return PARSER_UNEXPECTED_TOKEN;
    }
    return status;
}
