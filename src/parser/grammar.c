#include "../ast/ast.h"
#include "../err/err.h"
#include "../lexer/lexer.h"
#include "../pretty_printer/pretty_printer.h"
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

static enum parser_status __simple_command(struct lexer **lexer,
                                              struct ast_node **ast)
{
    (*ast)->type = NODE_SIMPLE_COMMAND;
    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;
    token = lexer_pop(*lexer);

    struct ast_node *ast_word =
        ast_create(convert_node_type(token.type), token.value);
    ast_add_node(ast, ast_word);

    token = lexer_peek(*lexer);
    while (token.type == TOKEN_WORD)
    {
        parser_status = element(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
        token = lexer_peek(*lexer);
    }

    if (token.type == TOKEN_ERROR)
        return PARSER_UNEXPECTED_TOKEN;
    return PARSER_OK;
}

enum parser_status simple_command_list(struct lexer **lexer,
                                       struct ast_node **ast)
{
    struct ast_node *ast_simple_command = ast_create(NODE_SIMPLE_COMMAND, NULL);
    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;
    token = lexer_pop(*lexer);

    struct ast_node *ast_word =
        ast_create(convert_node_type(token.type), token.value);
    ast_add_node(&ast_simple_command, ast_word);

    token = lexer_peek(*lexer);
    while (token.type == TOKEN_WORD)
    {
        parser_status = element(lexer, &ast_simple_command);
        if (parser_status != PARSER_OK)
            return parser_status;
        token = lexer_peek(*lexer);
    }

    ast_add_node(ast, ast_simple_command);

    if (token.type == TOKEN_ERROR)
        return PARSER_UNEXPECTED_TOKEN;
    return PARSER_OK;
}

enum parser_status simple_command(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    if ((*ast)->type == NODE_COMMAND)
        return __simple_command(lexer, ast);
    else if ((*ast)->type == NODE_LIST)
        return simple_command_list(lexer, ast);
    else
        return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status compound_list(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    while (token.type == TOKEN_BACKSLASHN)
        token = lexer_pop(*lexer);

    struct ast_node *ast_simple_command = ast_create(NODE_SIMPLE_COMMAND, NULL);
    parser_status = and_or(lexer, &ast_simple_command);

    if (parser_status != PARSER_OK)
        return parser_status;

    ast_add_node(ast, ast_simple_command);
    token = lexer_peek(*lexer);

    while (token.type == TOKEN_SEMICOLON || token.type == TOKEN_BACKSLASHN)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);

        while (token.type == TOKEN_BACKSLASHN)
            token = lexer_pop(*lexer);

        token = lexer_peek(*lexer);
        if (token.type == TOKEN_WORD)
        {
            struct ast_node *ast_simple_command2 =
                ast_create(NODE_SIMPLE_COMMAND, NULL);
            parser_status = and_or(lexer, &ast_simple_command2);
            if (parser_status != PARSER_OK)
                return parser_status;
            ast_add_node(ast, ast_simple_command2);
        }
        token = lexer_peek(*lexer);
    }

    if (token.type == TOKEN_SEMICOLON)
        lexer_pop(*lexer);

    while (token.type == TOKEN_BACKSLASHN)
        lexer_pop(*lexer);

    return PARSER_OK;
}

enum parser_status else_clause(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_ELSE)
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_else = ast_create(NODE_ELSE, NULL);
        ast_add_node(ast, ast_else);

        return compound_list(lexer, ast);
    }
    else if (token.type == TOKEN_ELIF)
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_elif = ast_create(NODE_ELIF, NULL);
        ast_add_node(ast, ast_elif);

        parser_status = compound_list(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;

        token = lexer_peek(*lexer);
        if (token.type != TOKEN_THEN)
            return PARSER_UNEXPECTED_TOKEN;

        token = lexer_pop(*lexer);
        struct ast_node *ast_then = ast_create(NODE_THEN, NULL);
        ast_add_node(ast, ast_then);

        parser_status = compound_list(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;

        token = lexer_peek(*lexer);
        if (token.type == TOKEN_ELSE || token.type == TOKEN_ELIF)
            return else_clause(lexer, ast);
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status rule_if(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_RULE_IF;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_IF)
        return PARSER_UNEXPECTED_TOKEN;

    token = lexer_pop(*lexer);
    struct ast_node *ast_if = ast_create(NODE_IF, NULL);
    ast_add_node(ast, ast_if);

    parser_status = compound_list(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);
    if (token.type != TOKEN_THEN)
        return PARSER_UNEXPECTED_TOKEN;

    token = lexer_pop(*lexer);
    struct ast_node *ast_then = ast_create(NODE_THEN, NULL);
    ast_add_node(ast, ast_then);

    parser_status = compound_list(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);
    if (token.type == TOKEN_ELSE || token.type == TOKEN_ELIF)
    {
        parser_status = else_clause(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
    }
    token = lexer_peek(*lexer);
    if (token.type == TOKEN_FI)
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_fi = ast_create(NODE_FI, NULL);
        ast_add_node(ast, ast_fi);

        return PARSER_OK;
    }
    else
        return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status shell_command(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_SHELL_COMMAND;

    return rule_if(lexer, ast);
}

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

enum parser_status pipeline(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_PIPELINE;

    return command(lexer, ast);
}

enum parser_status and_or(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_AND_OR;

    return pipeline(lexer, ast);
}

enum parser_status list(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_LIST;

    enum parser_status parser_status = PARSER_OK;

    parser_status = and_or(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    struct token token = lexer_peek(*lexer);

    while (token.type == TOKEN_SEMICOLON)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
        if (token.type == TOKEN_WORD)
        {
            if ((*ast)->type == NODE_SIMPLE_COMMAND)
            {
                struct ast_node *ast_list = ast_create(NODE_LIST, NULL);
                ast_add_node(&ast_list, *ast);
                *ast = ast_list;
            }

            struct ast_node *ast_and_or = ast_create(NODE_AND_OR, NULL);
            parser_status = and_or(lexer, &ast_and_or);
            if (parser_status != PARSER_OK)
                return parser_status;

            ast_add_node(ast, ast_and_or);
        }
        token = lexer_peek(*lexer);
    }
    if (token.type == TOKEN_ERROR)
        return PARSER_UNEXPECTED_TOKEN;
    return PARSER_OK;
}

struct ast_node *input(struct lexer **lexer, struct ast_node **ast)
{
    if (!lexer || !(*lexer))
        return parser_exit(PARSER_LEXER_NULL, ast);
    if (!(*ast))
        return parser_exit(PARSER_AST_NULL, ast);

    (*ast)->type = NODE_INPUT;

    enum parser_status parser_status = PARSER_OK;
    struct token token = lexer_peek(*lexer);

    switch (token.type)
    {
    case TOKEN_END_OF_INPUT:
        token = lexer_pop(*lexer);
        return parser_exit(PARSER_INPUT_EMPTY, ast);
        break;
    case TOKEN_BACKSLASHN:
        token = lexer_pop(*lexer);
        return parser_exit(PARSER_INPUT_EMPTY, ast);
        break;
    default:
        if (token.type == TOKEN_WORD || token.type == TOKEN_IF
            || token.type == TOKEN_ELSE || token.type == TOKEN_ELIF)
        {
            parser_status = list(lexer, ast);
            if (parser_status != PARSER_OK)
                return parser_exit(parser_status, ast);
            token = lexer_peek(*lexer);
            if (token.type != TOKEN_BACKSLASHN
                && token.type != TOKEN_END_OF_INPUT)
                return parser_exit(PARSER_UNEXPECTED_TOKEN, ast);
            token = lexer_pop(*lexer);
        }
        else
            return parser_exit(PARSER_UNEXPECTED_TOKEN, ast);
        break;
    }
    return parser_exit(PARSER_OK, ast);
}
