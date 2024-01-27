#define _POSIX_C_SOURCE 200809L
#include "parser.h"

enum parser_status command(struct lexer **lexer, struct ast_node **ast)
{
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
        // hlog("PASS SHELL COMMAND, %s", ERR_ERROR, token.value);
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
    {
        // hlog("PASS SIMPLE COMMAND: %s", ERR_ERROR, token.value);
        parser_status = simple_command(lexer, ast);
        // pretty_print(*ast);
        return parser_status;
    }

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
		else if (strchr(token.value, '=') != NULL)
		{
            char *var_name = strtok(token.value, "=");
            char *var_value = strtok(NULL, "=");
            if (!var_name || !var_value)
                return PARSER_UNEXPECTED_TOKEN;
            lexer_pop(*lexer);

            struct assignment *new_assignment = malloc(sizeof(struct assignment));
            new_assignment->name = strdup(var_name);
            new_assignment->value = strdup(var_value);
            new_assignment->next = g_42sh->assignment;
            g_42sh->assignment = new_assignment;

            return PARSER_OK;
        }
        else
        {
            return simple_command(lexer, ast);
        }
    }
    else
        return simple_command(lexer, ast);*/
}


void pretty_print_list(struct assignment *assignments)
{
    struct assignment *current = assignments;
    while (current != NULL)
	{
        printf("Variable: %s, Value: %s\n", current->name, current->value);
        current = current->next;
    }
}
