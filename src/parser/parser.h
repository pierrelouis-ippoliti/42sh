#ifndef PARSER_H
#define PARSER_H

#include <string.h>

#include "../ast/ast.h"
#include "../lexer/lexer.h"
#include "../main/shell.h"
#include "../pretty_printer/pretty_printer.h"
enum parser_status
{
    PARSER_OK,
    PARSER_UNEXPECTED_TOKEN,
    PARSER_INPUT_EMPTY,
    PARSER_LEXER_NULL,
    PARSER_AST_NULL
};

enum parser_status element(struct lexer **lexer, struct ast_node **ast);
enum parser_status compound_list(struct lexer **lexer, struct ast_node **ast);
enum parser_status else_clause(struct lexer **lexer, struct ast_node **ast);
enum parser_status command(struct lexer **lexer, struct ast_node **ast);
enum parser_status and_or(struct lexer **lexer, struct ast_node **ast);
enum parser_status list(struct lexer **lexer, struct ast_node **ast);
struct ast_node *input(struct lexer **lexer, struct ast_node **ast);

enum parser_status simple_command_list(struct lexer **lexer,
                                       struct ast_node **ast,
                                       struct token *first_word);
enum parser_status redirection(struct lexer **lexer, struct ast_node **ast);
enum parser_status prefix(struct lexer **lexer, struct ast_node **ast,
                          struct token *first_word);
enum parser_status simple_command(struct lexer **lexer, struct ast_node **ast,
                                  struct token *first_word);
enum parser_status rule_if(struct lexer **lexer, struct ast_node **ast);
enum parser_status shell_command(struct lexer **lexer, struct ast_node **ast);
enum parser_status pipeline(struct lexer **lexer, struct ast_node **ast);

enum parser_status funcdec(struct lexer **lexer, struct ast_node **ast,
                           struct token *first_word);

enum redirection_type convert_redir_type(enum token_type token);
struct ast_node *parser_exit(enum parser_status parser_status,
                             struct ast_node **ast, const char *origin);
struct ast_node *parse(struct lexer *lexer);
enum node_type convert_node_type(enum token_type token_type);

enum parser_status rule_while(struct lexer **lexer, struct ast_node **ast);
enum parser_status rule_until(struct lexer **lexer, struct ast_node **ast);
enum parser_status rule_for(struct lexer **lexer, struct ast_node **ast);

void pretty_print_list(struct assignment *assignments);
#endif /* ! PARSER_H */
