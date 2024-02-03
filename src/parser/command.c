#define _POSIX_C_SOURCE 200809L
#include "parser.h"

enum parser_status __cmd(struct token *token, struct lexer **lexer,
                         struct ast_node **ast)
{
    enum parser_status parser_status = PARSER_OK;
    struct token *first_word = hmalloc(sizeof(struct token));
    first_word->type = (*token).type;
    char *valtoken = hmalloc(sizeof(char) * (strlen((*token).value) + 1));
    strcpy(valtoken, (*token).value);
    first_word->value = valtoken;
    *token = lexer_pop(*lexer);
    *token = lexer_peek(*lexer);
    if ((*token).type == TOKEN_WORD
        && (strstr(first_word->value, "()") || !strcmp((*token).value, "()")
            || !strcmp((*token).value, "(")))
        parser_status = funcdec(lexer, ast, first_word);
    else
        parser_status = simple_command(lexer, ast, first_word);
    return parser_status;
}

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
        && (!strcmp(token.value, "{") || !strcmp(token.value, "if")
            || !strcmp(token.value, "for") || !strcmp(token.value, "while")
            || !strcmp(token.value, "until")))
    {
        parser_status = shell_command(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;

        token = lexer_peek(*lexer);
        while (token.type == TOKEN_IONUMBER || token.type == TOKEN_GREAT
               || token.type == TOKEN_LESS || token.type == TOKEN_DGREAT
               || token.type == TOKEN_GREATAND || token.type == TOKEN_LESSAND
               || token.type == TOKEN_CLOBBER || token.type == TOKEN_LESSGREAT)
        {
            parser_status = redirection(lexer, ast);
            if (parser_status != PARSER_OK)
                return parser_status;
        }
        return parser_status;
    }
    else if (token.type == TOKEN_WORD)
    {
        return __cmd(&token, lexer, ast);
    }
    else
        return simple_command(lexer, ast, NULL);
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
