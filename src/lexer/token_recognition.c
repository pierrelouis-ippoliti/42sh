#include "lexer.h"

static int can_form_operator(char last, char current)
{
    if (last == 0)
    {
        if (current == '&' || current == '|' || current == ';' || current == '<' || current == '>')
            return 1;
        else
            return 0;
    }
    else
    {
        if (last == '&' && current == '&')
            return 1;
        else if (last == '|' && current == '|')
            return 1;
        else if (last == ';' && current == ';')
            return 1;
        else if (last == '<' && current == '<')
            return 1;
        else if (last == '>' && current == '>')
            return 1;
        else if (last == '<' && current == '>')
            return 1;
        else if (last == '<' && current == '&')
            return 1;
        else if (last == '>' && current == '&')
            return 1;
        else if (last == '<' && current == '-')
            return 1;
        else if (last == '>' && current == '|')
            return 1;
        else
            return 0;
    }
    return 0;
}

static int is_ionumber(char *token_content, struct lexer *lexer)
{
    if (!token_content)
        return 0;

    while (*token_content != 0)
    {
        if (!isdigit(*token_content))
            return 0;
        token_content++;
    }

    int next_character = io_peek(lexer->input);
    if (next_character == '<' || next_character == '>')
        return 1;
    return 0;
}

struct lexer *token_recognition(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    if (lexer->curr_token.type != TOKEN_UNDEFINED && lexer->curr_token.type != TOKEN_ERROR)
    {
        hfree(lexer->curr_token.value);
        lexer->curr_token.value = NULL;
        lexer->curr_token.type = TOKEN_UNDEFINED;
    }

    int current = io_peek(lexer->input);
    int last = 0;
    int incr = 0;
    int is_quoted = 0;
    int last_part_of_operator = 0;
    int last_part_of_word = 0;
    char *token_content = NULL;

    if (current == EOF)
    {
        size_t length = strlen("END_OF_INPUT");
        token_content = hmalloc(sizeof(char) * (length + 1));
        strcpy(token_content, "END_OF_INPUT");
        *(token_content + length) = '\0';
        lexer->curr_token.value = token_content;
        lexer->curr_token.type = categorize_token(token_content, lexer);
        g_42sh->lexer = lexer;
        return lexer;
    }

    while (1)
    {
        if (current == EOF)
            break;
        else if (last_part_of_operator && !is_quoted && can_form_operator(last, current))
        {
            current = io_pop(lexer->input);
            g_42sh->buffer[incr++] = current;
            g_42sh->buffer_length++;
            last_part_of_operator = 1;
            last_part_of_word = 0;
        }
        else if (last_part_of_operator && !can_form_operator(last, current))
        {
            break;
        }
        else if ((current == '\\' || current == '\'' || current == '\"') && !is_quoted)
        {
            is_quoted = 1;
            current = io_pop(lexer->input);
            g_42sh->buffer[incr++] = current;
            g_42sh->buffer_length++;
            last_part_of_operator = 0;
            last_part_of_word = 1;
        }
        else if ((current == '$' || current == '`') && !is_quoted)
        {
            // A completer
        }
        else if (!is_quoted && can_form_operator(0, current))
        {
            last_part_of_operator = 1;
            last_part_of_word = 0;
            if (!g_42sh->buffer_length)
            {
                current = io_pop(lexer->input);
                g_42sh->buffer[incr++] = current;
                g_42sh->buffer_length++;
            }
            else
                break;
        }
        else if (!is_quoted && isblank(current))
        {
            if (!last)
                current = io_pop(lexer->input);
            else
                break;
        }
        else if (last_part_of_word)
        {
            current = io_pop(lexer->input);
            g_42sh->buffer[incr++] = current;
            g_42sh->buffer_length++;
            last_part_of_operator = 0;
            last_part_of_word = 1;
        }
        else if (current == '#')
        {
            while (current != EOF && current != '\n')
            {
                current = io_pop(lexer->input);
                current = io_peek(lexer->input);
            }
            last_part_of_operator = 0;
            last_part_of_word = 0;
        }
        else
        {
            current = io_pop(lexer->input);
            g_42sh->buffer[incr++] = current;
            g_42sh->buffer_length++;
            last_part_of_operator = 0;
            last_part_of_word = 1;
        }
        last = current;
        current = io_peek(lexer->input);
    }

    if (last != 0 && last != ' ')
    {
        g_42sh->buffer_length = strlen(g_42sh->buffer);
        token_content = hmalloc(sizeof(char) * (g_42sh->buffer_length + 1));
        strcpy(token_content, g_42sh->buffer);
        *(token_content + g_42sh->buffer_length) = '\0';
        lexer->curr_token.value = token_content;
        lexer->curr_token.type = categorize_token(token_content, lexer);
        g_42sh->lexer = lexer;
        return lexer;
    }
    else
        return token_recognition(lexer);
}
