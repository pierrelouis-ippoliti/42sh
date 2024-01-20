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

static void rule_two(struct lexer *lexer, int *lp_o, int *lp_w, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
    *lp_o = 1;
    *lp_w = 0;
}

static void rule_four(struct lexer *lexer, int *lp_o, int *lp_w, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
    *lp_o = 0;
    *lp_w = 1;
}

static void rule_six(struct lexer *lexer, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
}

static void rule_eight(struct lexer *lexer, int *lp_o, int *lp_w, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
    *lp_o = 0;
    *lp_w = 1;
}

static void rule_nine(struct lexer *lexer, int *lp_o, int *lp_w)
{
    int current = io_peek(lexer->input);
    while (current != EOF && current != '\n')
    {
        current = io_pop(lexer->input);
        current = io_peek(lexer->input);
    }
    *lp_o = 0;
    *lp_w = 0;
}

static void rule_ten(struct lexer *lexer, int *lp_o, int *lp_w, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->buffer[*incr] = current;
    *incr += 1;
    g_42sh->buffer_length++;
    *lp_o = 0;
    *lp_w = 1;
}

/*struct lexer *token_recognition(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    clean_current_token(lexer);

    int current = io_peek(lexer->input);
    int last = 0;
    int incr = 0;
    int is_quoted = 0;
    int lp_o = 0;
    int lp_w = 0;

    if (current == EOF)
        return handle_end_of_input(lexer);

    while (1)
    {
        if (current == EOF)
            break;
        else if (lp_o && !is_quoted
                 && can_form_operator(last, current))
            rule_two(lexer, &lp_o, &lp_w, &incr);
        else if (lp_o && !can_form_operator(last, current))
            break;
        else if (current == '\\' || current == '\'' || current == '\"')
        {
            if (!is_quoted)
                is_quoted = 1;
            else
                is_quoted = 0;
            rule_four(lexer, &lp_o, &lp_w, &incr);
        }
        else if (!is_quoted && can_form_operator(0, current))
        {
            lp_o = 1;
            lp_w = 0;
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
        else if (lp_w)
            rule_eight(lexer, &lp_o, &lp_w,
                       &incr);
        else if (current == '#')
            rule_nine(lexer, &lp_o, &lp_w);
        else
            rule_ten(lexer, &lp_o, &lp_w, &incr);
        last = current;
        current = io_peek(lexer->input);
    }

    if (last != 0 && last != ' ')
        return handle_last(lexer);
    else
        return token_recognition(lexer);
}*/

struct lexer_s
{
    int current;
    int last;
    int incr;
    int is_quoted;
    int lp_o; //last_part_of_operator
    int lp_w; //last_part_of_word
};

struct lexer *token_recognition(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    clean_current_token(lexer);

    struct lexer_s s = { io_peek(lexer->input), 0, 0, 0, 0, 0 };

    if (s.current == EOF)
        return handle_end_of_input(lexer);

    while (1)
    {
        if (s.current == EOF)
            break;
        else if (s.lp_o && !s.is_quoted && can_form_operator(s.last, s.current))
            rule_two(lexer, &s.lp_o, &s.lp_w, &s.incr);
        else if (s.lp_o && !can_form_operator(s.last, s.current))
            break;
        else if (s.current == '\\' || s.current == '\'' || s.current == '\"')
        {
            s.is_quoted = !s.is_quoted;
            rule_four(lexer, &s.lp_o, &s.lp_w, &s.incr);
        }
        else if (!s.is_quoted && can_form_operator(0, s.current))
        {
            s.lp_o = 1;
            s.lp_w = 0;
            if (!g_42sh->buffer_length)
                rule_six(lexer, &s.incr);
            else
                break;
        }
        else if (!s.is_quoted && isblank(s.current))
        {
            if (!s.last)
                s.current = io_pop(lexer->input);
            else
                break;
        }
        else if (s.lp_w)
            rule_eight(lexer, &s.lp_o, &s.lp_w, &s.incr);
        else if (s.current == '#')
            rule_nine(lexer, &s.lp_o, &s.lp_w);
        else
            rule_ten(lexer, &s.lp_o, &s.lp_w, &s.incr);
        s.last = s.current;
        s.current = io_peek(lexer->input);
    }
    return (s.last != 0 && s.last != ' ') ? handle_last(lexer)
                                          : token_recognition(lexer);
}
