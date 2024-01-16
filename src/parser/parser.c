#include "parser.h"

#include "../main/shell.h"
#include "../pretty_printer/pretty_printer.h"

enum redirection_type convert_redir_type(enum token_type token)
{
    if (token == TOKEN_OUTPUT)
    {
        return REDIR_OUTPUT;
    }
    else if (token == TOKEN_INPUT)
    {
        return REDIR_INPUT;
    }
    else if (token == TOKEN_CONCA_OUTPUT)
    {
        return REDIR_CONCA_OUTPUT;
    }
    else if (token == TOKEN_CONCA_INPUT)
    {
        return REDIR_CONCA_INPUT;
    }
    else if (token == TOKEN_DUP_OUTPUT)
    {
        return REDIR_DUP_OUTPUT;
    }
    else if (token == TOKEN_DUP_INPUT)
    {
        return REDIR_DUP_INPUT;
    }
    else if (token == TOKEN_READ_WRITE)
    {
        return REDIR_READ_WRITE;
    }
    return REDIR_ERROR;
}

enum node_type convert_node_type(enum token_type token_type)
{
    if (token_type == TOKEN_IF)
        return NODE_IF;
    else if (token_type == TOKEN_THEN)
        return NODE_THEN;
    else if (token_type == TOKEN_ELIF)
        return NODE_ELIF;
    else if (token_type == TOKEN_ELSE)
        return NODE_ELSE;
    else if (token_type == TOKEN_FI)
        return NODE_FI;
    else if (token_type == TOKEN_SEMICOLON)
        return NODE_SEMICOLON;
    else if (token_type == TOKEN_BACKSLASHN)
        return NODE_BACKSLASHN;
    else if (token_type == TOKEN_WORD)
        return NODE_WORD;
    else if (token_type == TOKEN_END_OF_INPUT)
        return NODE_END_OF_INPUT;
    else
        return NODE_PIPELINE;
}

struct ast_node *parser_exit(enum parser_status parser_status,
                             struct ast_node **ast, const char *origin)
{
    if (parser_status == PARSER_OK)
        return *ast;
    else
    {
        ast_destroy(&(g_42sh->ast));
        hlog("exited from: %s", ERR_WARN, origin);
        return NULL;
    }
}

struct ast_node *parse(struct lexer *lexer)
{
    if (!lexer)
    {
        hlog("lexer null in parse() in parser.c", ERR_ERROR, NULL);
        return NULL;
    }
    struct ast_node *ast_root = ast_create(NODE_ROOT, NULL);
    g_42sh->ast = ast_root;
    g_42sh->ast = input(&lexer, &g_42sh->ast);
    return g_42sh->ast;
}
