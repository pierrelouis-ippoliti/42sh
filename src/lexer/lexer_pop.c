#include "lexer.h"

struct token lexer_pop(struct lexer *lexer)
{
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    char *value = hmalloc(sizeof(char) * (g_42sh->vector->size + 1));
    strncpy(value, g_42sh->vector->data, g_42sh->vector->size);
    *(value + g_42sh->vector->size) = '\0';
    token.value = value;
    token.type = categorize_token(value, lexer);

    g_42sh->vector = vector_reset(g_42sh->vector, VECTOR_DEFAULT_SIZE);

    return token;
}
