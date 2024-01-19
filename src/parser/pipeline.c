#include "parser.h"

enum parser_status _pipeline(struct lexer **lexer, struct ast_node **ast)
{

    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;
    
    struct token token = lexer_peek(*lexer);
    while (token.type == TOKEN_NEWLINE)
        token = lexer_pop(*lexer);

    struct ast_node *ast_simple_command = ast_create(NODE_SIMPLE_COMMAND, NULL);
    parser_status = command(lexer, &ast_simple_command);

    if (parser_status != PARSER_OK)
        return parser_status;

    ast_add_node(ast, ast_simple_command);
    token = lexer_peek(*lexer);

    while (token.type == TOKEN_OR)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);

        while (token.type == TOKEN_NEWLINE)
            token = lexer_pop(*lexer);

        token = lexer_peek(*lexer);
        if (token.type == TOKEN_WORD)
        {
            struct ast_node *ast_simple_command2 = ast_create(NODE_SIMPLE_COMMAND, NULL);
            parser_status = command(lexer, &ast_simple_command2);
            if (parser_status != PARSER_OK)
                return (parser_status);
            ast_add_node(ast, ast_simple_command2);
        }
        else
            return PARSER_UNEXPECTED_TOKEN;
        token = lexer_peek(*lexer);
    }
    (*ast)->type = NODE_PIPELINE;

    while (token.type == TOKEN_NEWLINE)
        lexer_pop(*lexer);

    return PARSER_OK;
}

enum parser_status negation(struct lexer **lexer, struct ast_node **ast)
{
    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD && !strcmp(token.value, "!"))
    {
        (*ast)->type = NODE_NEGATION;
        token = lexer_pop(*lexer);
        struct ast_node *ast_pipeline = ast_create(NODE_PIPELINE, NULL);
        _pipeline(lexer, &ast_pipeline);
        ast_add_node(ast, ast_pipeline);
    }
    return (PARSER_OK);
}

enum parser_status pipeline(struct lexer **lexer, struct ast_node **ast)
{
    negation(lexer, ast);
    if ((*ast)->type != NODE_NEGATION)
        _pipeline(lexer, ast);
    return (PARSER_OK);
}
