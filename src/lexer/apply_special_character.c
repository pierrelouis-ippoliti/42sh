#include "lexer.h"

/*struct lexer *apply_special_character(struct lexer *lexer, char *string)
{
    io_pop(lexer->input);
    g_42sh->ionumber = 0;
    if (!strcmp(string, "#"))
    {
        int c = 1;
        while (c != 0 && c != EOF && c != '\n')
        {
            c = io_pop(lexer->input);
            c = io_peek(lexer->input);
        }
        return lexer;
    }
    strcpy(g_42sh->buffer, string);
    g_42sh->buffer_length = strlen(g_42sh->buffer);
    char *token_content = hmalloc(sizeof(char) * (g_42sh->buffer_length + 1));
    strcpy(token_content, g_42sh->buffer);
    *(token_content + g_42sh->buffer_length) = '\0';
    lexer->curr_token.type =
        evaluate_token_type(token_content, g_42sh->buffer_length);
    lexer->curr_token.value = token_content;
    g_42sh->lexer = lexer;
    return lexer;
}*/
