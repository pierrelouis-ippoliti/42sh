#include "lexer.h"

#include "../main/shell.h"

struct lexer *lexer_init(struct io_backend *input)
{
    struct lexer *lexer = malloc(sizeof(struct lexer));
    if (!lexer)
        return NULL;

    lexer->input = input;
    lexer->curr_token.type = TOKEN_UNDEFINED;
    g_42sh->lexer = lexer;
    return lexer;
}

void lexer_free(struct lexer *lexer)
{
    if (!lexer)
        return;
    free(lexer);
}
