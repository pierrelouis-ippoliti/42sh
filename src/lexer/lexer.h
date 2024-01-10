#ifndef LEXER_H
# define LEXER_H

#include "../io_backend/io_backend.h"

enum token_type
{
    TOKEN_IF,
    TOKEN_THEN,
    TOKEN_ELIF,
    TOKEN_ELSE,
    TOKEN_FI,
    TOKEN_SEMICOLON,
    TOKEN_BACKSLASHN,
    TOKEN_WORD,
    TOKEN_END_OF_INPUT,
    TOKEN_ERROR,
    TOKEN_UNDEFINED
};

struct token
{
    enum token_type type;
    char *value;
};

struct lexer
{
    struct token curr_token;
    struct io_backend *input;
};

/*
 * Initiate struct lexer
 * Set:
 *      - curr_token.type = UNDEFINED
 *      - input
 */
struct lexer *lexer_init(enum input_source input_source, const char *data);

/*
 * Destroy struct lexer
 */
void lexer_free(struct lexer *lexer);

/*
 * Returns the very next token to arrive from input stream (without increment)
 */
struct token lexer_peek(struct lexer *lexer);

/*
 * Returns the very next token to arrive from input stream (whith increment)
 */
struct token lexer_pop(struct lexer *lexer);

#endif
