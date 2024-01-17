#include "lexer.h"

struct lexer *update_current_token(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    if (lexer->curr_token.type != TOKEN_UNDEFINED
        && lexer->curr_token.type != TOKEN_ERROR)
    {
        hfree(lexer->curr_token.value);
        lexer->curr_token.type = TOKEN_UNDEFINED;
    }

    lexer = clear_spaces(lexer);
    int c = io_peek(lexer->input);
    if (c == EOF)
        return apply_special_character(lexer, "END_OF_INPUT");
    else if (c == '#')
        return apply_special_character(lexer, "#");
    else if (c == '\n')
        return apply_special_character(lexer, "\n");
    else if (c == ';')
        return apply_special_character(lexer, ";");
    else if (c == '|')
        return apply_special_character(lexer, "|");
    else if (c == '<' || c == '>')
        return apply_redir(lexer, c);
    else
        return apply_word(lexer, c);
}
