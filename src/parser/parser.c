#include "parser.h"

#include "../main/42sh.h"
#include "../pretty_printer/pretty_printer.h"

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
                             struct ast_node **ast)
{
    if (parser_status == PARSER_OK)
        return *ast;
    else
    {
        hlog("RETURN OF ERROR IN AST", ERR_ERROR, NULL);
        pretty_print(*ast);
        hlog("NUMBER OF CHILDREN: %ld", ERR_WARN, (*ast)->children[2]->children_count);
        ast_destroy(&(g_42sh->ast));
        hlog("PASS: %p", ERR_LOG, *ast);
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
    return input(&lexer, &ast_root);
}
