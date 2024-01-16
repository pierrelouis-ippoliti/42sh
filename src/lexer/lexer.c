#include "lexer.h"

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../main/42sh.h"

static char buffer[4096] = { 0 };
static size_t buffer_length = 0;
static int ionumber = 0;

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

    if (!strcmp(token_content, "END_OF_INPUT"))
        return TOKEN_END_OF_INPUT;
    else if (!strcmp(token_content, "if"))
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
    else if (!strcmp(token_content, ">") || !strcmp(token_content, ">|"))
        return TOKEN_OUTPUT;
    else if (!strcmp(token_content, "<"))
        return TOKEN_INPUT;
    else if (!strcmp(token_content, ">>"))
        return TOKEN_CONCA_OUTPUT;
    else if (!strcmp(token_content, "<<"))
        return TOKEN_CONCA_INPUT;
    else if (!strcmp(token_content, ">&"))
        return TOKEN_DUP_OUTPUT;
    else if (!strcmp(token_content, "<&"))
        return TOKEN_DUP_INPUT;
    else if (!strcmp(token_content, "<>"))
        return TOKEN_READ_WRITE;
    else if (!strcmp(token_content, "><"))
        return TOKEN_ERROR;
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

static struct lexer *apply_special_character(struct lexer *lexer, char *string)
{
    io_pop(lexer->input);
    ionumber = 0;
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
    g_42sh->lexer = lexer;
    return lexer;
}

// A FINIR DE CODER ET TESTER
size_t handle_single_quotes(void)
{
    size_t incr = 0;
    size_t sq_counter = 0;

    while (incr < buffer_length)
    {
        if (*(buffer + incr) == '\'')
        {
            if (incr == 0)
            {
                size_t incr_bis = incr;
                while (incr_bis != (buffer_length - 1))
                {
                    *(buffer + incr_bis) = *(buffer + incr_bis + 1);
                    incr_bis++;
                }
                *(buffer + incr_bis) = 0;
                buffer_length--;
                incr--;
            }
            else
            {
                if ((*(buffer + incr - 1) == '\\') && ((sq_counter % 2) != 0))
                {
                    size_t incr_bis = incr - 1;
                    while (incr_bis != (buffer_length - 1))
                    {
                        *(buffer + incr_bis) = *(buffer + incr_bis + 1);
                        incr_bis++;
                    }
                    *(buffer + incr_bis) = 0;
                    buffer_length--;
                }
            }
        }
        incr++;
    }

    return 0;
}

static struct lexer *apply_word(struct lexer *lexer, int c)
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
                    buffer[incr++] = c;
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
            buffer[incr++] = c;
            sq_counter++;
        }
        else if (c == ';' || c == '|')
        {
            if (sq_counter == 0 || ((sq_counter % 2) != 0))
            {
                c = io_pop(lexer->input);
                buffer[incr++] = c;
            }
            else
                break;
        }
        else
        {
            c = io_pop(lexer->input);
            buffer[incr++] = c;
        }
        c = io_peek(lexer->input);
    }

    buffer_length = strlen(buffer);
    if (isDigit == 2)
    {
        lexer->curr_token.type = TOKEN_IONUMBER;
        ionumber = 1;
    }
    else
    {
        ionumber = 0;
        lexer->curr_token.type = evaluate_token_type(buffer, buffer_length);
    }
    char *token_content = hmalloc(sizeof(char) * (buffer_length + 1));
    strcpy(token_content, buffer);
    *(token_content + incr) = '\0';
    lexer->curr_token.value = token_content;
    g_42sh->lexer = lexer;

    return lexer;
}

static struct lexer *apply_redir(struct lexer *lexer, int c)
{
    int incr = 0;
    ionumber = 0;
    while (c != 0 && c != EOF && !isblank(c) && c != '\n' && c != ';'
           && incr < 2)
    {
        if (incr == 1 && c != '<' && c != '>' && c != '&' && c != '|')
            break;
        c = io_pop(lexer->input);
        buffer[incr++] = c;
        c = io_peek(lexer->input);
    }
    buffer_length = strlen(buffer);
    lexer->curr_token.type = evaluate_token_type(buffer, buffer_length);

    char *token_content = hmalloc(sizeof(char) * (buffer_length + 1));
    strcpy(token_content, buffer);
    *(token_content + incr) = '\0';
    lexer->curr_token.value = token_content;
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
    else if (c == '<' || c == '>')
        return apply_redir(lexer, c);
    else
        return apply_word(lexer, c);
}

void pretty_print_token(struct token token)
{
    if (token.type == TOKEN_WORD)
        hlog("word: %s", ERR_LOG, token.value);
    else if (token.type == TOKEN_IONUMBER)
        hlog("io_number: \"%s\"", ERR_LOG, token.value);
    else
        hlog("%s", ERR_LOG, TOKENS[token.type]);
}

struct token lexer_pop(struct lexer *lexer)
{
    // hlog("CALL POP", ERR_LOG, NULL);
    struct token token = { .type = TOKEN_ERROR, .value = NULL };
    if (!lexer)
        return token;

    handle_single_quotes();

    char *value = hmalloc(sizeof(char) * (buffer_length + 1));
    strcpy(value, buffer);
    *(value + buffer_length) = '\0';
    token.value = value;
    if (ionumber == 2)
        ionumber = 0;
    if (ionumber == 0)
        token.type = evaluate_token_type(value, buffer_length);
    else
    {
        token.type = TOKEN_IONUMBER;
        ionumber = 2;
    }
    memset(buffer, 0, sizeof(buffer));
    buffer_length = 0;

    return token;
}

struct token lexer_peek(struct lexer *lexer)
{
    // hlog("CALL PEEK", ERR_LOG, NULL);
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
            if (ionumber == 0)
                token.type = evaluate_token_type(value, buffer_length);
            else
                token.type = TOKEN_IONUMBER;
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
