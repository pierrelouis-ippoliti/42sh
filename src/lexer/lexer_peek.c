#include "lexer.h"

struct token lexer_peek(struct lexer *lexer)
{
    // hlog("CALL PEEK", ERR_LOG, NULL);
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    if (lexer->input)
    {
        if (g_42sh->buffer_length)
        {
            char *value = hmalloc(sizeof(char) * (g_42sh->buffer_length + 1));
            strcpy(value, g_42sh->buffer);
            *(value + g_42sh->buffer_length) = '\0';
            token.value = value;
            if (g_42sh->ionumber == 0)
                token.type = evaluate_token_type(value, g_42sh->buffer_length);
            else
                token.type = TOKEN_IONUMBER;
            lexer->curr_token = token;
            return token;
        }
        else
        {
            lexer = update_current_token(lexer);
            if (!lexer)
                return token;
            token = lexer->curr_token;
            return token;
        }
    }
    return lexer->curr_token;
}
