#include "parser.h"

enum parser_status and_or(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;
    parser_status = pipeline(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;
    struct token token = lexer_peek(*lexer);
    if (parser_status == PARSER_OK 
        && (token.type == TOKEN_OR_IF || token.type == TOKEN_AND_IF))
    {
        hlog("PASS HERE", ERR_LOG, NULL);
        short *i = hmalloc(sizeof(short));
        if (token.type == TOKEN_OR_IF)
            *i = 1;
        else
            *i = 0;
        struct ast_node *ch = ast_create(NODE_AND_OR, i);
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
        while (token.type == TOKEN_NEWLINE)
        {
            token = lexer_pop(*lexer);

            struct ast_node *ast_new_node = NULL;
            if (token.type == TOKEN_OR_IF)
                ast_new_node = ast_create(NODE_OR_IF, NULL);
            else if (token.type == TOKEN_AND_IF)
                ast_new_node = ast_create(NODE_AND_IF, NULL);
            ast_add_node(ast, ast_new_node);

            token = lexer_peek(*lexer);
            while (token.type == TOKEN_NEWLINE)
            {
                token = lexer_peek(*lexer);
                token = lexer_pop(*lexer);
            }

            struct ast_node *ast_pipeline = ast_create(NODE_PIPELINE, NULL);
            parser_status = pipeline(lexer, &ast_pipeline);
            if (parser_status != PARSER_OK)
                return parser_status;
            ast_add_node(ast, ast_pipeline);
            token = lexer_peek(*lexer);

            /*ast_add_node(&child, ch);
            parser_status = pipeline(lexer, &ch);
            child = ch;
            token = lexer_peek(*lexer);
            if (parser_status != PARSER_OK)
                return parser_status;*/
        }
    }
    return parser_status;
}
