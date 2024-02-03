#include "parser.h"

enum parser_status funcdec(struct lexer **lexer, struct ast_node **ast,
                           struct token *first_word)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    struct token token = *first_word;
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;

    token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;

    if (strstr(first_word->value, "()"))
    {
        token = lexer_peek(*lexer);
    }
    else if (!strcmp(token.value, "()"))
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
    }
    else
    {
        if (token.type != TOKEN_WORD
            || (token.type == TOKEN_WORD && strcmp(token.value, "(")))
            return PARSER_UNEXPECTED_TOKEN;

        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);

        if (token.type != TOKEN_WORD
            || (token.type == TOKEN_WORD && strcmp(token.value, ")")))
            return PARSER_UNEXPECTED_TOKEN;

        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
    }

    while (token.type == TOKEN_NEWLINE)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
    }
    // if (strstr(first_word->value, "()"))
    //     first_word->value[strlen(first_word->value) - 2] = 0;
    struct ast_node *ast_function = ast_create(NODE_FUNDEF, first_word->value);
    struct ast_node *ast_fct = ast_create(NODE_ROOT, NULL);
    enum parser_status parser_status = shell_command(lexer, &ast_fct);
    if (parser_status != PARSER_OK)
        return parser_status;
    ast_add_node(&ast_function, ast_fct);
    ast_add_node(&g_42sh->func_ast, ast_function);

    return PARSER_OK;
}
