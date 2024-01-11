#ifndef PARSER_H
#define PARSER_H

#include "../ast/ast.h"
#include "../lexer/lexer.h"

enum parser_status
{
    PARSER_OK,
    PARSER_UNEXPECTED_TOKEN,
    PARSER_LEXER_NULL,
    PARSER_AST_NULL
};

struct simple_command
{
    struct word word;
    struct element *elements;
};

struct element
{
    struct word word;
};

struct ast *parser_exit(enum parser_status parser_status, struct lexer **lexer, struct ast **ast);

#endif
