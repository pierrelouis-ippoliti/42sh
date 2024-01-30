#include "lexer.h"

struct token lexer_peek(struct lexer *lexer)
{
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    if (!(lexer->input))
         return token;

    if (!g_42sh->vector)
        return token;

    if (g_42sh->vector->size)
    {
        char *value = hmalloc(sizeof(char) * (g_42sh->vector->size + 1));
        strncpy(value, g_42sh->vector->data, g_42sh->vector->size);
        *(value + g_42sh->vector->size) = '\0';
        token.value = value;
        if (g_42sh->ionumber == 0)
            token.type = categorize_token(value, lexer);
        else
            token.type = TOKEN_IONUMBER;
        lexer->curr_token = token;
        // hlog("LEXER PEEK: %s, %s", ERR_WARN, TOKENS[token.type],
        // token.value);
        return token;
    }
    else
    {
        lexer = token_recognition(lexer);
        if (!lexer)
            return token;
        token = lexer->curr_token;
        // hlog("LEXER PEEK: %s, %s", ERR_WARN, TOKENS[token.type],
        // token.value);
        return token;
    }

    // hlog("LEXER PEEK: %s, %s", ERR_WARN, TOKENS[lexer->curr_token.type],
    // lexer->curr_token.value);
    return lexer->curr_token;
}
