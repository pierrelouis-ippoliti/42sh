#include "lexer.h"

/*struct lexer *apply_word(struct lexer *lexer, int c)
{
    int incr = 0;
    char first_character = c;
    size_t sq_counter = 0;
    int isDigit = 0;
    while (c != 0 && c != EOF)
    {
        if (isDigit <= 1 && isdigit(c) > 0)
            isDigit = 1;
        else if ((c == '<' || c == '>') && isDigit == 1)
        {
            isDigit = 2;
            break;
        }
        else
            isDigit = 3;
        if (isblank(c))
        {
            if (first_character == '\'')
            {
                if ((sq_counter % 2) != 0)
                {
                    c = io_pop(lexer->input);
                    g_42sh->buffer[incr++] = c;
                }
                else
                    break;
            }
            else if (isblank(first_character))
            {
                c = io_pop(lexer->input);
                break;
            }
            else
                break;
        }
        else if (c == '\'')
        {
            c = io_pop(lexer->input);
            g_42sh->buffer[incr++] = c;
            sq_counter++;
        }
        else if (c == ';' || c == '|')
        {
            if (sq_counter == 0 || ((sq_counter % 2) != 0))
            {
                c = io_pop(lexer->input);
                g_42sh->buffer[incr++] = c;
            }
            else
                break;
        }
        else
        {
            c = io_pop(lexer->input);
            g_42sh->buffer[incr++] = c;
        }
        c = io_peek(lexer->input);
    }

    g_42sh->buffer_length = strlen(g_42sh->buffer);
    if (isDigit == 2)
    {
        lexer->curr_token.type = TOKEN_IONUMBER;
        g_42sh->ionumber = 1;
    }
    else
    {
        g_42sh->ionumber = 0;
        lexer->curr_token.type =
            evaluate_token_type(g_42sh->buffer, g_42sh->buffer_length);
    }
    char *token_content = hmalloc(sizeof(char) * (g_42sh->buffer_length + 1));
    strcpy(token_content, g_42sh->buffer);
    *(token_content + incr) = '\0';
    lexer->curr_token.value = token_content;
    g_42sh->lexer = lexer;

    return lexer;
}*/
