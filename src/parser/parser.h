#ifndef PARSER_H
#define PARSER_H

#include "../ast/ast.h"
#include "../lexer/lexer.h"

enum parser_status
{
    PARSER_OK,
    PARSER_UNEXPECTED_TOKEN,
    PARSER_INPUT_EMPTY,
    PARSER_LEXER_NULL,
    PARSER_AST_NULL
};

/*struct simple_command
{
    struct word word;
    struct element *elements;
};

struct element
{
    struct word word;
};*/

struct ast_node *parser_exit(enum parser_status parser_status,
                             struct ast_node **ast);
struct ast_node *parse(struct lexer *lexer);
struct ast_node *input(struct lexer **lexer, struct ast_node **ast);
enum node_type convert_node_type(enum token_type token_type);

enum parser_status and_or(struct lexer **lexer, struct ast_node **ast);

#endif /* ! PARSER_H */
