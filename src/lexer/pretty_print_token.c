#include "lexer.h"

void pretty_print_token(struct token token)
{
    if (token.type == TOKEN_WORD)
        hlog("word: %s", ERR_LOG, token.value);
    else if (token.type == TOKEN_IONUMBER)
        hlog("io_number: \"%s\"", ERR_LOG, token.value);
    else
        hlog("%s", ERR_LOG, TOKENS[token.type]);
}
