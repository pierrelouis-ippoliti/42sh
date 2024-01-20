#include "lexer.h"

static int can_form_operator(char last, char current)
{
    if (last == 0)
    {
        if (current == '&' || current == '|' || current == ';' || current == '<'
            || current == '>' || current == '\n')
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

static struct lexer *handle_end_of_input(struct lexer *lexer)
{
    char *token_content = NULL;
    size_t length = strlen("END_OF_INPUT");
    token_content = hmalloc(sizeof(char) * (length + 1));
    strcpy(token_content, "END_OF_INPUT");
    *(token_content + length) = '\0';
    lexer->curr_token.value = token_content;
    lexer->curr_token.type = categorize_token(token_content, lexer);
    g_42sh->lexer = lexer;
    return lexer;
}

static struct lexer *handle_last(struct lexer *lexer)
{
    char *token_content = NULL;
    g_42sh->buffer_length = strlen(g_42sh->buffer);
    token_content = hmalloc(sizeof(char) * (g_42sh->buffer_length + 1));
    strcpy(token_content, g_42sh->buffer);
    *(token_content + g_42sh->buffer_length) = '\0';
    lexer->curr_token.value = token_content;
    lexer->curr_token.type = categorize_token(token_content, lexer);
    g_42sh->lexer = lexer;
    return lexer;
}

static void clean_current_token(struct lexer *lexer)
{
    if (lexer->curr_token.type != TOKEN_UNDEFINED
        && lexer->curr_token.type != TOKEN_ERROR)
    {
        hfree(lexer->curr_token.value);
        lexer->curr_token.value = NULL;
        lexer->curr_token.type = TOKEN_UNDEFINED;
    }
}

static void rule_two(struct lexer *lexer, int *last_part_of_operator, int *last_part_of_word, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
    *last_part_of_operator = 1;
    *last_part_of_word = 0;
}

static void rule_four(struct lexer *lexer, int *last_part_of_operator, int *last_part_of_word, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
    *last_part_of_operator = 0;
    *last_part_of_word = 1;
}

static void rule_six(struct lexer *lexer, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
}

static void rule_eight(struct lexer *lexer, int *last_part_of_operator, int *last_part_of_word, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
    *last_part_of_operator = 0;
    *last_part_of_word = 1;
}

static void rule_nine(struct lexer *lexer, int *last_part_of_operator, int *last_part_of_word)
{
    int current = io_peek(lexer->input);
    while (current != EOF && current != '\n')
    {
        current = io_pop(lexer->input);
        current = io_peek(lexer->input);
    }
    *last_part_of_operator = 0;
    *last_part_of_word = 0;
}

static void rule_ten(struct lexer *lexer, int *last_part_of_operator, int *last_part_of_word, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
    *last_part_of_operator = 0;
    *last_part_of_word = 1;
}

struct lexer *token_recognition(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    clean_current_token(lexer);

    int current = io_peek(lexer->input);
    int last = 0;
    int incr = 0;
    int is_quoted = 0;
    int last_part_of_operator = 0;
    int last_part_of_word = 0;

    if (current == EOF)
        return handle_end_of_input(lexer);

    while (1)
    {
        if (current == EOF)
            break;
        else if (last_part_of_operator && !is_quoted
                 && can_form_operator(last, current))
            rule_two(lexer, &last_part_of_operator, &last_part_of_word, &incr);
        else if (last_part_of_operator && !can_form_operator(last, current))
            break;
        else if (current == '\\' || current == '\'' || current == '\"')
        {
            if (!is_quoted)
                is_quoted = 1;
            else
                is_quoted = 0;
            rule_four(lexer, &last_part_of_operator, &last_part_of_word, &incr);
        }
        else if (!is_quoted && can_form_operator(0, current))
        {
            last_part_of_operator = 1;
            last_part_of_word = 0;
            if (!g_42sh->buffer_length)
                rule_six(lexer, &incr);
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
            rule_eight(lexer, &last_part_of_operator, &last_part_of_word, &incr);
        else if (current == '#')
            rule_nine(lexer, &last_part_of_operator, &last_part_of_word);
        else
            rule_ten(lexer, &last_part_of_operator, &last_part_of_word, &incr);
        last = current;
        current = io_peek(lexer->input);
    }

    if (last != 0 && last != ' ')
        return handle_last(lexer);
    else
        return token_recognition(lexer);
}
