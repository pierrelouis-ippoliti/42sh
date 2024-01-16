#include "lexer.h"

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../main/42sh.h"

static char buffer[4096] = { 0 };
static size_t buffer_length = 0;

struct lexer *lexer_init(struct io_backend *input)
{
    struct lexer *lexer = malloc(sizeof(struct lexer));
    if (!lexer)
        return NULL;

    lexer->input = input;
    lexer->curr_token.type = TOKEN_UNDEFINED;
    g_42sh->lexer = lexer;
    return lexer;
}

void lexer_free(struct lexer *lexer)
{
    if (!lexer)
        return;
    free(lexer);
}

static int check_if_word(char *token_content, size_t token_size)
{
    if (!token_content)
        return 0;

    if (*token_content == '\'')
    {
        if (*(token_content + token_size - 1) == '\'')
            return 1;
        return 0;
    }
    return 1;
}

static int evaluate_token_type(char *token_content, size_t token_size)
{
    if (!token_content)
        return TOKEN_ERROR;

    if (!strcmp(token_content, "if"))
        return TOKEN_IF;
    else if (!strcmp(token_content, "then"))
        return TOKEN_THEN;
    else if (!strcmp(token_content, "elif"))
        return TOKEN_ELIF;
    else if (!strcmp(token_content, "else"))
        return TOKEN_ELSE;
    else if (!strcmp(token_content, "fi"))
        return TOKEN_FI;
    else if (!strcmp(token_content, ";"))
        return TOKEN_SEMICOLON;
    else if (!strcmp(token_content, "\n"))
        return TOKEN_BACKSLASHN;
    else if (!strcmp(token_content, "|"))
        return TOKEN_PIPE;
    else if (!strcmp(token_content, "END_OF_INPUT"))
        return TOKEN_END_OF_INPUT;
    else if (check_if_word(token_content, token_size))
        return TOKEN_WORD;
    else
        return TOKEN_ERROR;
}

static struct lexer *clear_spaces(struct lexer *lexer)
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

// returns value
static char *remove_singlequote(char *buffer, size_t buffer_length)
{
    buffer_length = buffer_length + 1;
    /*char *value = buffer;
    size_t count = 0;
    while (*value != 0)
    {
        if (*value == '\'')
        {
            hlog("first: %d", ERR_ERROR, count);
            char *val = value + 1;
            size_t co = count;
            while (*val && *val != '\'')
            {
                val++;
                co++;
            }
            if (*val == '\'')
            {
                hlog("second: %d", ERR_ERROR, co);
                for (size_t i = count; i < buffer_length - count; i++)
                {
                    buffer[i] = buffer[i + 1];
                }
                hlog("first after: %s", ERR_ERROR, buffer);
                for (size_t i = co; i < buffer_length - co; i++)
                {
                    buffer[i] = buffer[i + 1];
                }
                hlog("second after: %s", ERR_ERROR, buffer);
                buffer_length = buffer_length - 2;
                buffer = hrealloc(buffer, sizeof(char) * buffer_length);
            }
        }
        value++;
        count++;
    }
    hlog("buffer: %s", ERR_ERROR, buffer);*/
    return buffer;
}

static struct lexer *apply_special_character(struct lexer *lexer, char *string)
{
    io_pop(lexer->input);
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
    strcpy(buffer, string);
    buffer_length = strlen(buffer);
    char *token_content = hmalloc(sizeof(char) * (buffer_length + 1));
    strcpy(token_content, buffer);
    *(token_content + buffer_length) = '\0';
    lexer->curr_token.type = evaluate_token_type(token_content, buffer_length);
    lexer->curr_token.value = token_content;
    lexer->curr_token.value =
        remove_singlequote(lexer->curr_token.value, buffer_length);
    g_42sh->lexer = lexer;
    return lexer;
}

static struct lexer *apply_word(struct lexer *lexer, int c)
{
    int incr = 0;
    while (c != 0 && c != EOF && !isblank(c) && c != '\n' && c != ';' && c != '|')
    {
        c = io_pop(lexer->input);
        buffer[incr++] = c;
        c = io_peek(lexer->input);
    }

    buffer_length = strlen(buffer);
    char *token_content = hmalloc(sizeof(char) * (buffer_length + 1));
    strcpy(token_content, buffer);
    *(token_content + incr) = '\0';
    lexer->curr_token.type = evaluate_token_type(token_content, buffer_length);
    lexer->curr_token.value = token_content;
    lexer->curr_token.value =
        remove_singlequote(lexer->curr_token.value, buffer_length);
    g_42sh->lexer = lexer;
    return lexer;
}

static struct lexer *update_current_token(struct lexer *lexer)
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
    else
        return apply_word(lexer, c);
}

struct token lexer_pop(struct lexer *lexer)
{
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    char *value = hmalloc(sizeof(char) * (buffer_length + 1));
    strcpy(value, buffer);
    *(value + buffer_length) = '\0';
    token.value = value;
    token.type = evaluate_token_type(value, buffer_length);
    token.value = remove_singlequote(value, buffer_length);
    memset(buffer, 0, sizeof(buffer));
    buffer_length = 0;

    return token;
}

struct token lexer_peek(struct lexer *lexer)
{
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    if (lexer->input)
    {
        if (buffer_length)
        {
            char *value = hmalloc(sizeof(char) * (buffer_length + 1));
            strcpy(value, buffer);
            *(value + buffer_length) = '\0';
            token.value = value;
            token.type = evaluate_token_type(buffer, buffer_length);
            token.value = remove_singlequote(value, buffer_length);
            lexer->curr_token = token;
            return token;
        }
        else
        {
            lexer = update_current_token(lexer);
            if (!lexer)
                return token;
            token = lexer->curr_token;
            return token;
        }
    }
    return lexer->curr_token;
}
