#include "parser.h"

enum parser_status command(struct lexer **lexer, struct ast_node **ast)
{
    hlog("Calling command", 0, NULL);
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    (*ast)->type = NODE_COMMAND;
    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_ERROR || token.type == TOKEN_EOI)
        return PARSER_UNEXPECTED_TOKEN;

    if (token.type == TOKEN_WORD
        && (!strcmp(token.value, "{")
            || !strcmp(token.value, "if")
            || !strcmp(token.value, "for")
            || !strcmp(token.value, "while")
            || !strcmp(token.value, "until")))
    {
        parser_status = shell_command(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;

        token = lexer_peek(*lexer);
        while (token.type == TOKEN_IONUMBER || token.type == TOKEN_GREAT || token.type == TOKEN_LESS
            || token.type == TOKEN_DGREAT || token.type == TOKEN_GREATAND || token.type == TOKEN_LESSAND
            || token.type == TOKEN_CLOBBER || token.type == TOKEN_LESSGREAT)
        {
            parser_status = redirection(lexer, ast);
            if (parser_status != PARSER_OK)
                return parser_status;
        }
        return parser_status;
    }
    else
        return simple_command(lexer, ast);

    /*else if (token.type == TOKEN_WORD)
    {
        if (!strcmp(token.value, "if"))
        {
            enum parser_status redir_status = shell_command(lexer, ast);
            token = lexer_peek(*lexer);
            while (redir_status == PARSER_OK && token.type == TOKEN_WORD)
            {
                redir_status = redirection(lexer, ast);
                if (redir_status != PARSER_OK)
                    return PARSER_UNEXPECTED_TOKEN;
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
        return simple_command(lexer, ast);*/
}
