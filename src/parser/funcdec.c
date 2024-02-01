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

    struct ast_node *ast_word = ast_create(NODE_WORD, token.value);
    ast_add_node(ast, ast_word);

    token = lexer_peek(*lexer);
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

    while (token.type == TOKEN_NEWLINE)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
    }

    return shell_command(lexer, ast);
}
