#include "lexer.h"

static int can_form_operator(char last, char current, int *operators_counter)
{
    if (last == 0)
    {
        if (current == '&' || current == '|' || current == ';' || current == '<'
            || current == '>' || current == '\n')
        {
            (*operators_counter)++;
            return 1;
        }
        else
            return 0;
    }
    else
    {
        if (*operators_counter >= 2)
            return 0;
        else if ((last == '&' && current == '&')
                 || (last == '|' && current == '|')
                 || (last == ';' && current == ';')
                 || (last == '<' && current == '<')
                 || (last == '>' && current == '>')
                 || (last == '<' && current == '>')
                 || (last == '<' && current == '&')
                 || (last == '>' && current == '&')
                 || (last == '<' && current == '-')
                 || (last == '>' && current == '|'))
        {
            (*operators_counter)++;
            return 1;
        }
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
    token_content = hmalloc(sizeof(char) * (g_42sh->vector->size + 1));
    strncpy(token_content, (char *)g_42sh->vector->data, g_42sh->vector->size);
    *(token_content + g_42sh->vector->size) = '\0';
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
    g_42sh->vector = vector_append(g_42sh->vector, current);
    *incr += 1;
    *lp_o = 1;
    *lp_w = 0;
}

static void rule_four(struct lexer *lexer, int *lp_o, int *lp_w, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->vector = vector_append(g_42sh->vector, current);
    *incr += 1;
    *lp_o = 0;
    *lp_w = 1;
}

static void rule_six(struct lexer *lexer, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->vector = vector_append(g_42sh->vector, current);
    *incr += 1;
}

static void rule_eight(struct lexer *lexer, int *lp_o, int *lp_w, int *incr)
{
    int current = io_pop(lexer->input);
    g_42sh->vector = vector_append(g_42sh->vector, current);
    *incr += 1;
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
    g_42sh->vector = vector_append(g_42sh->vector, current);
    *incr += 1;
    *lp_o = 0;
    *lp_w = 1;
}

struct lexer_s
{
    int current;
    int last;
    int incr;
    int is_quoted;
    int lp_o; // last_part_of_operator
    int lp_w; // last_part_of_word
};

int __token_recognition(struct lexer *lexer, struct lexer_s *s,
                        int *operators_counter)
{
    if ((*s).current == EOF)
        return 1;
    else if ((*s).lp_o && !(*s).is_quoted
             && can_form_operator((*s).last, (*s).current, operators_counter))
        rule_two(lexer, &(*s).lp_o, &(*s).lp_w, &(*s).incr);
    else if ((*s).lp_o
             && !can_form_operator((*s).last, (*s).current, operators_counter))
        return 1;
    else if ((*s).current == '\\' || (*s).current == '\''
             || (*s).current == '\"')
    {
        if ((*s).current == '\\' && (*s).is_quoted)
        {
            if (io_peek(lexer->input) == 't')
            {
                (*s).current = '\t';
                io_pop(lexer->input);
            }
        }
        else
            (*s).is_quoted = !(*s).is_quoted;
        rule_four(lexer, &(*s).lp_o, &(*s).lp_w, &(*s).incr);
    }
    else if (!(*s).is_quoted
             && can_form_operator(0, (*s).current, operators_counter))
    {
        (*s).lp_o = 1;
        (*s).lp_w = 0;
        if (!g_42sh->vector->size)
            rule_six(lexer, &(*s).incr);
        else
            return 1;
    }
    else if (!(*s).is_quoted && isblank((*s).current))
    {
        if (!(*s).last)
            (*s).current = io_pop(lexer->input);
        else
            return 1;
    }
    else if ((*s).lp_w)
        rule_eight(lexer, &(*s).lp_o, &(*s).lp_w, &(*s).incr);
    else if ((*s).current == '#')
        rule_nine(lexer, &(*s).lp_o, &(*s).lp_w);
    else
        rule_ten(lexer, &(*s).lp_o, &(*s).lp_w, &(*s).incr);
    (*s).last = (*s).current;
    (*s).current = io_peek(lexer->input);
    return 0;
}

struct lexer *token_recognition(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    clean_current_token(lexer);

    struct lexer_s s = { io_peek(lexer->input), 0, 0, 0, 0, 0 };
    int operators_counter = 0;

    if (s.current == EOF)
        return handle_end_of_input(lexer);
    while (1)
    {
        if (__token_recognition(lexer, &s, &operators_counter) == 1)
            break;
    }
    return (s.last != 0 && s.last != ' ') ? handle_last(lexer)
                                          : token_recognition(lexer);
}
