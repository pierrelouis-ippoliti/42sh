#include "lexer.h"

struct token lexer_pop(struct lexer *lexer)
{
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    char *value = hmalloc(sizeof(char) * (g_42sh->buffer_length + 1));
    strcpy(value, g_42sh->buffer);
    *(value + g_42sh->buffer_length) = '\0';
    token.value = value;
    token.type = categorize_token(value, lexer);

    memset(g_42sh->buffer, 0, 4096);
    g_42sh->buffer_length = 0;
    return token;
}
