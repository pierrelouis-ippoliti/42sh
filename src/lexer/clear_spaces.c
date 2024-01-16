#include "lexer.h"

struct lexer *clear_spaces(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    char c = io_peek(lexer->input);
    while (c == ' ')
    {
        c = io_pop(lexer->input);
        c = io_peek(lexer->input);
    }
    return lexer;
}
