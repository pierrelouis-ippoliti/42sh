#ifndef LEXER_H
# define LEXER_H

#include <stddef.h>

enum token_type
{
    IF,
    THEN,
    ELIF,
    ELSE,
    FI,
    SEMICOLON,
    BACKSLAHSN,
    SIMPLEQUOTE,
    WORD
};

struct token
{
    enum token_type type;
    char *value;
};

struct lexer
{
    struct token *tokens;
    size_t len; 
};

#endif
