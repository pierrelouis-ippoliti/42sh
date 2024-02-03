#include "parser.h"

#include "../ast/ast.h"
#include "../main/shell.h"
#include "../pretty_printer/pretty_printer.h"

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

    int current = io_peek(lexer->input);
    while (current == '#')
    {
        while (current != '\n' && current != EOF)
        {
            current = io_pop(lexer->input);
        }
        current = io_peek(lexer->input);
    }

    struct ast_node *ast_root = ast_create(NODE_ROOT, NULL);
    g_42sh->ast = ast_root;

    struct token next_token = lexer_peek(lexer);
    if (next_token.type == TOKEN_EOI || next_token.type == TOKEN_NEWLINE)
    {
        struct ast_node *input_node = ast_create(NODE_INPUT, NULL);
        ast_add_node(&ast_root, input_node);
        g_42sh->ast = input_node;
    }
    else
    {
        g_42sh->ast = input(&lexer, &g_42sh->ast);
    }

    return g_42sh->ast;
}
