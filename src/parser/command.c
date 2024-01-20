#include "parser.h"

enum parser_status command(struct lexer **lexer, struct ast_node **ast)
{
    hlog("Calling command", 0, NULL);
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    (*ast)->type = NODE_COMMAND;
    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_ERROR || token.type == TOKEN_EOI)
    {
        hlog("Expected command, got %d token", ERR_LOG, token.type, NULL);
        return PARSER_UNEXPECTED_TOKEN;
    }
    else if (token.type == TOKEN_WORD)
    {
        if (!strcmp(token.value, "if"))
        {
            enum parser_status redir_status = shell_command(lexer, ast);
            token = lexer_peek(*lexer);
            while (redir_status == PARSER_OK && token.type == TOKEN_WORD)
            {
                redir_status = redirection(lexer, ast);
                if (redir_status != PARSER_OK)
                {
                    hlog("error from: %s", ERR_LOG, "while redir");
                    return PARSER_UNEXPECTED_TOKEN;
                }
                token = lexer_peek(*lexer);
            }
            return redir_status;
        }
        else if (!strcmp(token.value, "while"))
        {
            return rule_while(lexer, ast);
        }
        else if (!strcmp(token.value, "until"))
        {
            return rule_until(lexer, ast);
        }
        else if (!strcmp(token.value, "for"))
        {
            return rule_for(lexer, ast);
        }
        else
        {
            return simple_command(lexer, ast);
        }
    }
    else
        return simple_command(lexer, ast);
}
