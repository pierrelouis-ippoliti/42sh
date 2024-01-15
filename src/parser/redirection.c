#include "parser.h"

// Warning: function is 37 lines long
enum parser_status redirection(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;
    struct token token = lexer_peek(*lexer);
    (*ast)->type = NODE_REDIRECTION;
    if (token.type == TOKEN_IONUMBER)
    {
        struct ast_node *ast_io = ast_create(NODE_IONUMBER, NULL);
        ast_io->value = hmalloc(sizeof(int));
        *((int *)ast_io->value) = atoi(token.value);
        ast_add_node(ast, ast_io);
        token = lexer_pop(*lexer);
    }
    (*ast)->value = hmalloc(sizeof(enum redirection_type));
    token = lexer_peek(*lexer);
    if (token.type == TOKEN_OUTPUT)
    {
        *((enum redirection_type *)((*ast)->value)) = REDIR_OUTPUT;
    }
    else if (token.type == TOKEN_INPUT)
    {
        *((enum redirection_type *)((*ast)->value)) = REDIR_INPUT;
    }
    else if (token.type == TOKEN_CONCA_OUTPUT)
    {
        *((enum redirection_type *)((*ast)->value)) = REDIR_CONCA_OUTPUT;
    }
    else if (token.type == TOKEN_CONCA_INPUT)
    {
        *((enum redirection_type *)((*ast)->value)) = REDIR_CONCA_INPUT;
    }
    else if (token.type == TOKEN_DUP_OUTPUT)
    {
        *((enum redirection_type *)((*ast)->value)) = REDIR_DUP_OUTPUT;
    }
    else if (token.type == TOKEN_DUP_INPUT)
    {
        *((enum redirection_type *)((*ast)->value)) = REDIR_DUP_INPUT;
    }
    else if (token.type == TOKEN_READ_WRITE)
    {
        *((enum redirection_type *)((*ast)->value)) = REDIR_READ_WRITE;
    }
    else
        return PARSER_UNEXPECTED_TOKEN;
    token = lexer_pop(*lexer);
    token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;

    struct ast_node *ast_word = ast_create(NODE_WORD, token.value);
    ast_add_node(ast, ast_word);
    return PARSER_OK;
}
