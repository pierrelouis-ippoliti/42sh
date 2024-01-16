#include "lexer.h"

struct token lexer_pop(struct lexer *lexer)
{
    // hlog("CALL POP", ERR_LOG, NULL);
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    handle_single_quotes();

    char *value = hmalloc(sizeof(char) * (g_42sh->buffer_length + 1));
    strcpy(value, g_42sh->buffer);
    *(value + g_42sh->buffer_length) = '\0';
    token.value = value;
    if (g_42sh->ionumber == 2)
        g_42sh->ionumber = 0;
    if (g_42sh->ionumber == 0)
        token.type = evaluate_token_type(value, g_42sh->buffer_length);
    else
    {
        token.type = TOKEN_IONUMBER;
        g_42sh->ionumber = 2;
    }
    memset(g_42sh->buffer, 0, 4096);
    g_42sh->buffer_length = 0;

    return token;
}
