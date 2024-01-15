#ifndef LEXER_H
#define LEXER_H

#include "../io_backend/io_backend.h"

enum token_type
{
    TOKEN_IF = 0,
    TOKEN_THEN = 1,
    TOKEN_ELIF = 2,
    TOKEN_ELSE = 3,
    TOKEN_FI = 4,
    TOKEN_SEMICOLON = 5,
    TOKEN_BACKSLASHN = 6,
    TOKEN_PIPE = 7,
    TOKEN_WORD = 8,
    TOKEN_END_OF_INPUT = 9,
    TOKEN_ERROR = 10,
    TOKEN_UNDEFINED = 11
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
struct lexer *lexer_init(struct io_backend *input);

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

#endif /* ! LEXER_H */
