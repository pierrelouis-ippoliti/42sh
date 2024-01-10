#ifndef PARSER_H
#define PARSER_H

#include "../ast/ast.h"
#include "../lexer/lexer.h"

// struct ast *parse(struct lexer *lexer);

void wrong_look_ahead(struct lexer *lexer, char *symbol);

#endif /* ! PARSER_H */
