#include "parser.h"

enum parser_status shell_command(struct lexer **lexer, struct ast_node **ast)
{
    //    hlog("PASS SHELL_COMMAND", ERR_LOG, NULL);
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_SHELL_COMMAND;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);

    if (token.type == TOKEN_WORD && (!strcmp(token.value, "{")))
    {
        token = lexer_pop(*lexer);
        parser_status = compound_list(lexer, ast);
        if (parser_status != PARSER_OK)
            return PARSER_UNEXPECTED_TOKEN;
        token = lexer_pop(*lexer);
        if (token.type != TOKEN_WORD && (!strcmp(token.value, "}")))
            return PARSER_UNEXPECTED_TOKEN;
        token = lexer_pop(*lexer);
        return PARSER_OK;
    }
    else if (token.type == TOKEN_WORD && (!strcmp(token.value, "(")))
    {
        token = lexer_pop(*lexer);
        parser_status = compound_list(lexer, ast);
        if (parser_status != PARSER_OK)
            return PARSER_UNEXPECTED_TOKEN;
        token = lexer_pop(*lexer);
        if (token.type != TOKEN_WORD && (!strcmp(token.value, ")")))
            return PARSER_UNEXPECTED_TOKEN;
        token = lexer_pop(*lexer);
        return PARSER_OK;
    }
    else if (token.type == TOKEN_WORD && (!strcmp(token.value, "if")))
        return rule_if(lexer, ast);
    else if (token.type == TOKEN_WORD && (!strcmp(token.value, "while")))
        return rule_while(lexer, ast);
    else if (token.type == TOKEN_WORD && (!strcmp(token.value, "until")))
        return rule_until(lexer, ast);
    else if (token.type == TOKEN_WORD && (!strcmp(token.value, "for")))
        return rule_for(lexer, ast);
    return PARSER_UNEXPECTED_TOKEN;
}
