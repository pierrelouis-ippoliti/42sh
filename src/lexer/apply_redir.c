#include "lexer.h"

/*struct lexer *apply_redir(struct lexer *lexer, int c)
{
    int incr = 0;
    g_42sh->ionumber = 0;
    while (c != 0 && c != EOF && !isblank(c) && c != '\n' && c != ';'
           && incr < 2)
    {
        if (incr == 1 && c != '<' && c != '>' && c != '&' && c != '|')
            break;
        c = io_pop(lexer->input);
        g_42sh->buffer[incr++] = c;
        c = io_peek(lexer->input);
    }
    g_42sh->buffer_length = strlen(g_42sh->buffer);
    lexer->curr_token.type =
        evaluate_token_type(g_42sh->buffer, g_42sh->buffer_length);

    char *token_content = hmalloc(sizeof(char) * (g_42sh->buffer_length + 1));
    strcpy(token_content, g_42sh->buffer);
    *(token_content + incr) = '\0';
    lexer->curr_token.value = token_content;
    g_42sh->lexer = lexer;
    return lexer;
}*/
