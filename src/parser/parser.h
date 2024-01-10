#ifndef PARSER_H
#define PARSER_H

#include "../ast/ast.h"
#include "../lexer/lexer.h"

struct simple_command
{
    struct word word;
    struct element *elements;
};

struct element
{
    struct word word;
};

// struct ast *parse(struct lexer *lexer);

void wrong_look_ahead(struct lexer *lexer, char *symbol);

#endif
