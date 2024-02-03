#include "parser.h"

enum parser_status list(struct lexer **lexer, struct ast_node **ast)
{
    //    hlog("PASS LIST", ERR_LOG, NULL);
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

    if ((token.type == TOKEN_SEMI) || (token.type == TOKEN_AND))
    {
        struct ast_node *ast_list = ast_create(NODE_LIST, NULL);
        ast_add_node(&ast_list, *ast);
        *ast = ast_list;

        while ((token.type == TOKEN_SEMI) || (token.type == TOKEN_AND))
        {
            token = lexer_pop(*lexer);
            token = lexer_peek(*lexer);
            if (token.type == TOKEN_SEMI)
                return PARSER_UNEXPECTED_TOKEN;
            else if (token.type == TOKEN_WORD
                     && (strcmp(token.value, "if")
                         && strcmp(token.value, "then")
                         && strcmp(token.value, "else")
                         && strcmp(token.value, "elif")))
            {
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
    }

    return PARSER_OK;
}
