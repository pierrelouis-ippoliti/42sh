#include "parser.h"

int is_reserved_word(const char *value)
{
    if (!strcmp(value, "!"))
        return 1;
    if (!strcmp(value, "do"))
        return 1;
    if (!strcmp(value, "esac"))
        return 1;
    if (!strcmp(value, "in"))
        return 1;
    if (!strcmp(value, "{"))
        return 1;
    if (!strcmp(value, "}"))
        return 1;
    if (!strcmp(value, "done"))
        return 1;
    if (!strcmp(value, "fi"))
        return 1;
    if (!strcmp(value, "then"))
        return 1;
    if (!strcmp(value, "elif"))
        return 1;
    if (!strcmp(value, "for"))
        return 1;
    if (!strcmp(value, "until"))
        return 1;
    if (!strcmp(value, "case"))
        return 1;
    if (!strcmp(value, "else"))
        return 1;
    if (!strcmp(value, "if"))
        return 1;
    if (!strcmp(value, "while"))
        return 1;
    return 0;
}

enum parser_status compound_list(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    while (token.type == TOKEN_NEWLINE)
        token = lexer_pop(*lexer);

    parser_status = and_or(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);

    if (token.type == TOKEN_SEMI || token.type == TOKEN_NEWLINE
        || token.type == TOKEN_AND)
    {
        struct ast_node *ast_compound_list =
            ast_create(NODE_COMPOUND_LIST, NULL);
        ast_add_node(&ast_compound_list, *ast);
        *ast = ast_compound_list;

        while (token.type == TOKEN_SEMI || token.type == TOKEN_NEWLINE
               || token.type == TOKEN_AND)
        {
            token = lexer_pop(*lexer);
            token = lexer_peek(*lexer);
            while (token.type == TOKEN_NEWLINE)
                token = lexer_pop(*lexer);

            token = lexer_peek(*lexer);
            if (token.type == TOKEN_WORD && is_reserved_word(token.value) == 0)
            {
                struct ast_node *ast_and_or = ast_create(NODE_AND_OR, NULL);
                parser_status = and_or(lexer, &ast_and_or);
                if (parser_status != PARSER_OK)
                    return parser_status;
                ast_add_node(ast, ast_and_or);
            }
            token = lexer_peek(*lexer);
        }
    }

    if (token.type == TOKEN_SEMI || token.type == TOKEN_AND)
        token = lexer_pop(*lexer);

    token = lexer_peek(*lexer);
    while (token.type == TOKEN_NEWLINE)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
    }

    return PARSER_OK;
}
