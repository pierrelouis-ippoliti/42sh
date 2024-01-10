#include "lexer.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../io_backend/io_backend.h"

struct lexer *lexer_init(struct io_backend *input)
{
    struct lexer *lexer = malloc(sizeof(struct lexer));
    if (!lexer)
        return NULL;

    lexer->input = input;
    lexer->curr_token.type = TOKEN_UNDEFINED;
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
        if (*(token_content + token_size) == '\'')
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
    while (c != 0 && c != EOF && c != ' ')
    {
        c = io_pop(lexer->input);
        c = io_peek(lexer->input);
    }
    return lexer;
}

static struct lexer *update_current_token(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    if (lexer->curr_token.type != TOKEN_UNDEFINED
        && lexer->curr_token.type != TOKEN_ERROR)
    {
        free(lexer->curr_token.value);
        lexer->curr_token.type = TOKEN_UNDEFINED;
    }

    int c = io_peek(lexer->input);
    size_t incr = 0;
    char buffer[4096] = { 0 };

    lexer = clear_spaces(lexer);

    while (c != 0 && c != EOF && c != ' ')
    {
        c = io_pop(lexer->input);
        buffer[incr++] = c;
        c = io_peek(lexer->input);
    }

    if (c == EOF)
        strcpy(buffer, "END_OF_INPUT");

    size_t token_size = strlen(buffer);
    char *token_content = malloc(sizeof(char) * (token_size + 1));
    strcpy(token_content, buffer);
    *(token_content + incr) = '\0';
    lexer->curr_token.type = evaluate_token_type(token_content, token_size);

    return lexer;
}

struct token lexer_pop(struct lexer *lexer)
{
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    if (lexer->input)
    {
        lexer = update_current_token(lexer);
        if (!lexer)
            return token;
        token = lexer->curr_token;
        return token;
    }
    return token;
}

struct token lexer_peek(struct lexer *lexer)
{
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    if (lexer->curr_token.type == TOKEN_UNDEFINED)
        return lexer_pop(lexer);
    return lexer->curr_token;
}
