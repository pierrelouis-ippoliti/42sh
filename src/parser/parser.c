#include "parser.h"

#include "../main/shell.h"
#include "../pretty_printer/pretty_printer.h"
#include "../ast/ast.h"

enum redirection_type convert_redir_type(enum token_type token)
{
    if (token == TOKEN_GREAT)
        return REDIR_OUTPUT;
    else if (token == TOKEN_LESS)
        return REDIR_INPUT;
    else if (token == TOKEN_DGREAT)
        return REDIR_CONCA_OUTPUT;
    else if (token == TOKEN_CLOBBER)
        return REDIR_NOCLOBBER;
    else if (token == TOKEN_GREATAND)
        return REDIR_DUP_OUTPUT;
    else if (token == TOKEN_LESSAND)
        return REDIR_DUP_INPUT;
    else if (token == TOKEN_LESSGREAT)
        return REDIR_READ_WRITE;
    return REDIR_ERROR;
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
