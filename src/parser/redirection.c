#include "parser.h"

enum parser_status redirection(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;
    struct token token = lexer_peek(*lexer);
    (*ast)->type = NODE_REDIRECTION;
    (*ast)->value = hmalloc(sizeof(enum redirection_type));
    if (token.type == TOKEN_IONUMBER)
    {
        struct ast_node *ast_io = ast_create(NODE_IONUMBER, NULL);
        ast_io->value = hmalloc(sizeof(int));
        *((int *)ast_io->value) = atoi(token.value);
        ast_add_node(ast, ast_io);
        token = lexer_pop(*lexer);
    }
    token = lexer_peek(*lexer);
    token = lexer_pop(*lexer);
    pretty_print_token(token);
    if (convert_redir_type(token.type) != REDIR_ERROR)
    {
        *((enum redirection_type *)((*ast)->value)) =
            convert_redir_type(token.type);
    }
    else
    {
        hlog("error convert redir", ERR_LOG, NULL);
        return PARSER_UNEXPECTED_TOKEN;
    }
    token = lexer_peek(*lexer);
    pretty_print_token(token);
    if (token.type != TOKEN_WORD)
    {
        hlog("error not word", ERR_LOG, NULL);
        return PARSER_UNEXPECTED_TOKEN;
    }
    token = lexer_pop(*lexer);

    struct ast_node *ast_word = ast_create(NODE_WORD, token.value);
    ast_add_node(ast, ast_word);
    return PARSER_OK;
}
