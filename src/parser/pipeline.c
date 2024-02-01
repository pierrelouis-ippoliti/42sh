#include "parser.h"

enum parser_status _pipeline(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    parser_status = command(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;
    struct token token = lexer_peek(*lexer);

    if (token.type == TOKEN_OR)
    {
        struct ast_node *ast_pipeline = ast_create(NODE_PIPELINE, NULL);
        ast_add_node(&ast_pipeline, *ast);
        *ast = ast_pipeline;

        while (token.type == TOKEN_OR)
        {
            token = lexer_pop(*lexer);
            token = lexer_peek(*lexer);

            while (token.type == TOKEN_NEWLINE)
            {
                token = lexer_pop(*lexer);
                token = lexer_peek(*lexer);
            }

            struct ast_node *ast_simple_command =
                ast_create(NODE_SIMPLE_COMMAND, NULL);
            parser_status = command(lexer, &ast_simple_command);
            if (parser_status != PARSER_OK)
                return parser_status;
            ast_add_node(ast, ast_simple_command);

            token = lexer_peek(*lexer);
        }
    }

    return PARSER_OK;
}

enum parser_status negation(struct lexer **lexer, struct ast_node **ast)
{
    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD && !strcmp(token.value, "!"))
    {
        (*ast)->type = NODE_NEGATION;
        token = lexer_pop(*lexer);

        enum parser_status parser_status = PARSER_OK;

        struct ast_node *ast_pipeline = ast_create(NODE_PIPELINE, NULL);
        parser_status = _pipeline(lexer, &ast_pipeline);
        if (parser_status != PARSER_OK)
            return parser_status;
        ast_add_node(ast, ast_pipeline);
    }
    return (PARSER_OK);
}

enum parser_status pipeline(struct lexer **lexer, struct ast_node **ast)
{
    // hlog("PASS PIPELINE", ERR_LOG, NULL);
    negation(lexer, ast);
    if ((*ast)->children_count == 0
        || ((*ast)->children_count > 0
            && (*ast)->children[0]->type != NODE_NEGATION))
    {
        enum parser_status parser_status = PARSER_OK;
        parser_status = _pipeline(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
    }

    return (PARSER_OK);
}
