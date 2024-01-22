#include "parser.h"

enum parser_status rule_assignment(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;

    char *var_name = strtok(token.value, "=");
    char *var_value = strtok(NULL, "=");
    if (!var_name || !var_value)
        return PARSER_UNEXPECTED_TOKEN;
    lexer_pop(*lexer);

    struct ast_node *assignment_node = ast_create(NODE_ASSIGNMENT, NULL);
    ast_add_node(ast, assignment_node);

    return PARSER_OK;
}

enum parser_status rule_variable_substitution(struct lexer **lexer,
                                              struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD || token.value[0] != '$')
        return PARSER_UNEXPECTED_TOKEN;

    char *var_name = token.value + 1;
    lexer_pop(*lexer);

    struct ast_node *substitution_node = ast_create(NODE_SUBSTITUTION, NULL);
    substitution_node->var_name = strdup(var_name);
    ast_add_node(ast, substitution_node);

    return PARSER_OK;
}
