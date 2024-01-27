#include "parser.h"

static enum parser_status __simple_command(struct lexer **lexer,
                                           struct ast_node **ast)
{
    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    int prefix_count = 0;
    while (token.type == TOKEN_IONUMBER
           || convert_redir_type(token.type) != REDIR_ERROR)
    {
        parser_status = prefix(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
        prefix_count++;
        token = lexer_peek(*lexer);
    }
    if (token.type != TOKEN_WORD)
    {
        if (prefix_count > 0)
            return PARSER_OK;
        return PARSER_UNEXPECTED_TOKEN;
    }
    token = lexer_pop(*lexer);
    struct ast_node *ast_word = ast_create(NODE_WORD, token.value);
    ast_add_node(ast, ast_word);
    token = lexer_peek(*lexer);
    while (token.type == TOKEN_WORD || token.type == TOKEN_IONUMBER
           || convert_redir_type(token.type) != REDIR_ERROR)
    {
        // hlog("token in while loop: %s", ERR_LOG, TOKENS[token.type]);
        hlog("CALL ELEMENT", ERR_LOG, NULL);
        parser_status = element(lexer, ast);
        if (parser_status != PARSER_OK)
        {
            hlog("error from: %s -> %s", ERR_LOG, "while element", token.value);
            return parser_status;
        }
        token = lexer_peek(*lexer);
    }
    // pretty_print(*ast);

    if (token.type == TOKEN_ERROR)
    {
        hlog("error from: %s", ERR_LOG, "end __command");
        return PARSER_UNEXPECTED_TOKEN;
    }
    return PARSER_OK;
}

enum parser_status simple_command_list(struct lexer **lexer,
                                       struct ast_node **ast)
{
    struct ast_node *ast_simple_command = ast_create(NODE_SIMPLE_COMMAND, NULL);
    enum parser_status status = __simple_command(lexer, &ast_simple_command);

    ast_add_node(ast, ast_simple_command);

    return status;
}

enum parser_status simple_command(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    if ((*ast)->type == NODE_COMMAND)
    {
        (*ast)->type = NODE_SIMPLE_COMMAND;
        return __simple_command(lexer, ast);
    }
    else if ((*ast)->type == NODE_LIST)
        return simple_command_list(lexer, ast);
    else
        return PARSER_UNEXPECTED_TOKEN;
}
