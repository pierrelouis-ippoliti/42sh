#include "parser.h"

enum parser_status _pipeline(struct lexer **lexer, struct ast_node **ast)
{
    // hlog("CALLING _PIPELINE", 1, NULL);
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct ast_node *pipel = ast_create(NODE_PIPELINE, NULL);

    struct token token = lexer_peek(*lexer);
    /*while (token.type == TOKEN_NEWLINE)
        token = lexer_pop(*lexer);*/
    struct ast_node *ast_simple_command = ast_create(NODE_SIMPLE_COMMAND, NULL);
    // hlog("debut pipe calling command", 0, NULL);
    parser_status = command(lexer, &ast_simple_command);

    if (parser_status != PARSER_OK)
        return parser_status;

    ast_add_node(&pipel, ast_simple_command);
    token = lexer_peek(*lexer);

    // hlog("token: %d", 0, token.type, NULL);
    // hlog("token or: %d", 0, TOKEN_OR, NULL);
    while (token.type == TOKEN_OR)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);

        while (token.type == TOKEN_NEWLINE)
            token = lexer_pop(*lexer);

        token = lexer_peek(*lexer);
        if (token.type == TOKEN_WORD)
        {
            struct ast_node *ast_simple_command2 =
                ast_create(NODE_SIMPLE_COMMAND, NULL);
            // hlog("boucle pipe: calling command", 0, NULL);
            parser_status = command(lexer, &ast_simple_command2);
            if (parser_status != PARSER_OK)
                return (parser_status);
            ast_add_node(&pipel, ast_simple_command2);
        }
        else
        {
            // hlog("Expected token Word after '|'", 2, NULL);
            return PARSER_UNEXPECTED_TOKEN;
        }
        token = lexer_peek(*lexer);
    }

    while (token.type == TOKEN_NEWLINE)
    {
        hlog("INFINITE LOOP HERE", ERR_ERROR, NULL);
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
    }
    ast_add_node(ast, pipel);
    return PARSER_OK;
}

enum parser_status negation(struct lexer **lexer, struct ast_node **ast)
{
    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_WORD && !strcmp(token.value, "!"))
    {
        struct ast_node *ast_neg = ast_create(NODE_NEGATION, NULL);
        ast_add_node(ast, ast_neg);
        token = lexer_pop(*lexer);
        // hlog("Pipeline de negation", 1, NULL);
        _pipeline(lexer, &ast_neg);
    }
    return (PARSER_OK);
}

enum parser_status pipeline(struct lexer **lexer, struct ast_node **ast)
{
    negation(lexer, ast);
    if ((*ast)->children_count == 0
        || ((*ast)->children_count > 0
            && (*ast)->children[0]->type != NODE_NEGATION))
    {
        _pipeline(lexer, ast);
    }

    return (PARSER_OK);
}
