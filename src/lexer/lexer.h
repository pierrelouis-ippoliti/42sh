#ifndef LEXER_H
# define LEXER_H

#include "../io_backend/io_backend.h"

enum token_type
{
    IF,
    THEN,
    ELIF,
    ELSE,
    FI,
    SEMICOLON,
    BACKSLASHN,
    WORD,
    ERROR,
    UNDEFINED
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

struct lexer *lexer_init(void);
void lexer_free(struct lexer *lexer);
struct token lexer_peek(struct lexer *lexer);
struct token lexer_pop(struct lexer *lexer);

#endif
