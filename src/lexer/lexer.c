#include "lexer.h"

#include "../main/shell.h"

struct lexer *lexer_init(struct io_backend *input)
{
    struct lexer *lexer = hmalloc(sizeof(struct lexer));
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
    hfree(lexer);
}

void pretty_print_token(struct token token)
{
    if (token.type == TOKEN_WORD)
        hlog("word: %s", ERR_LOG, token.value);
    else if (token.type == TOKEN_IONUMBER)
        hlog("io_number: \"%s\"", ERR_LOG, token.value);
    else
        hlog("%s", ERR_LOG, TOKENS[token.type]);
}
