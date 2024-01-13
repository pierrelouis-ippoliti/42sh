#include "../ast/ast.h"
#include "../err/err.h"
#include "../lexer/lexer.h"
#include "../pretty_printer/pretty_printer.h"
#include "parser.h"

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
