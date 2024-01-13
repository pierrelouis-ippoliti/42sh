#include "../ast/ast.h"
#include "../err/err.h"
#include "../lexer/lexer.h"
#include "parser.h"
#include "../pretty_printer/pretty_printer.h"

/*
 * Complete grammar:
 *      input =
 *          list '\n'
 *        | list EOF
 *        | '\n'
 *        | EOF
 *        ;
 *
 *      list = and_or { ( ';' | '&' ) and_or } [ ';' | '&' ] ;
 *
 *      and_or = pipeline { ( '&&' || '||' ) {'\n'} pipeline } ;
 *
 *      pipeline = ['!'] command { '|' {'\n'} command } ;
 *
 *      command =
 *          simple_command
 *        | shell_command { redirection }
 *        | funcdec { redirection }
 *        ;
 *
 *     simple_command =
 *          prefix { prefix }
 *        | { prefix } WORD { element }
 *        ;
 *
 *     shell_command =
 *         '{' compound_list '}'
 *       | '(' compound_list ')'
 *       | rule_for
 *       | rule_while
 *       | rule_until
 *       | rule_case
 *       | rule_if
 *       ;
 *
 *    funcdec = WORD '(' ')' {'\n'} shell_command ;
 *
 *    redirection =
 *         [IONUMBER] ( '>' | '<' | '>>' | '>&' | '<&' | '>|' | '<>' ) WORD
 *       | [IONUMBER] ( '<<' | '<<-' ) HEREDOC
 *       ;
 *
 *    prefix =
 *         ASSIGNMENT_WORD
 *       | redirection
 *       ;
 *
 *    element =
 *         WORD
 *       | redirection
 *       ;
 *
 *    compound_list =
 *        {'\n'} and_or { ( ';' | '&' | '\n' ) {'\n'} and_or } [ ';' | '&' ]
 * {'\n'} ;
 *
 *    rule_for = 'for' WORD ( [';'] | [ {'\n'} 'in' { WORD } ( ';' | '\n' ) ] )
 * {'\n'} 'do' compound_list 'done' ;
 *
 *    rule_while = 'while' compound_list 'do' compound_list 'done' ;
 *
 *    rule_until = 'until' compound_list 'do' compound_list 'done' ;
 *
 *    rule_case = 'case' WORD {'\n'} 'in' {'\n'} [case_clause] 'esac' ;
 *
 *    rule_if = 'if' compound_list 'then' compound_list [ else_clause ] 'fi' ;
 *
 *    else_clause =
 *        'else' compound_list
 *      | 'elif' compound_list 'then' compound_list [ else_clause ]
 *      ;
 *
 *    case_clause = case_item { ';;' {'\n'} case_item } [';;'] {'\n'} ;
 *
 *    case_item = ['('] WORD { '|' WORD } ')' {'\n'} [compound_list] ;
 */

enum parser_status element(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;

    token = lexer_pop(*lexer);
    struct ast_node *ast_word =
        ast_create(convert_node_type(token.type), token.value);
    ast_add_node(ast, ast_word);

    // hlog("ADDED NODE_WORD in element with value: %s", ERR_LOG, token.value);

    return PARSER_OK;
}

static enum parser_status simple_command_root(struct lexer **lexer,
                                              struct ast_node **ast)
{
    (*ast)->type = NODE_SIMPLE_COMMAND;
    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;
    token = lexer_pop(*lexer);

    struct ast_node *ast_word =
        ast_create(convert_node_type(token.type), token.value);
    ast_add_node(ast, ast_word);

    // hlog("ADDED NODE_WORD in simple_command_root with value: %s", ERR_LOG, token.value);

    token = lexer_peek(*lexer);
    while (token.type == TOKEN_WORD)
    {
        parser_status = element(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
        token = lexer_peek(*lexer);
    }

    if (token.type == TOKEN_ERROR)
        return PARSER_UNEXPECTED_TOKEN;
    return PARSER_OK;
}

enum parser_status simple_command_list(struct lexer **lexer,
                                       struct ast_node **ast)
{
    struct ast_node *ast_simple_command = ast_create(NODE_SIMPLE_COMMAND, NULL);
    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_WORD)
        return PARSER_UNEXPECTED_TOKEN;
    token = lexer_pop(*lexer);

    struct ast_node *ast_word =
        ast_create(convert_node_type(token.type), token.value);
    ast_add_node(&ast_simple_command, ast_word);

    // hlog("ADDED NODE_WORD in simple_command_list with value: %s", ERR_LOG, token.value);

    token = lexer_peek(*lexer);
    while (token.type == TOKEN_WORD)
    {
        parser_status = element(lexer, &ast_simple_command);
        if (parser_status != PARSER_OK)
            return parser_status;
        token = lexer_peek(*lexer);
    }

    ast_add_node(ast, ast_simple_command);
    // hlog("ADDED simple_command to parent in simple_command_list", ERR_LOG, NULL);

    if (token.type == TOKEN_ERROR)
        return PARSER_UNEXPECTED_TOKEN;
    return PARSER_OK;
}

enum parser_status simple_command(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    if ((*ast)->type == NODE_ROOT || (*ast)->type == NODE_SIMPLE_COMMAND)
        return simple_command_root(lexer, ast);
    else if ((*ast)->type == NODE_LIST)
        return simple_command_list(lexer, ast);
    else
        return PARSER_UNEXPECTED_TOKEN;
}

/* enum parser_status compound_list(struct lexer **lexer, struct ast_node **ast)
 * {
 *      hlog("Enter in compound_list in parser", ERR_LOG, NULL);
 *      if (!(*lexer))
 *          return PARSER_LEXER_NULL;
 *      if (!(*ast))
 *          return PARSER_AST_NULL;
 *
 *      enum parser_status parser_status = PARSER_OK;
 *
 *      struct token token = lexer_peek(*lexer);
 *      while (token.type == TOKEN_BACKSLASHN)
 *      {
 *          token = lexer_pop(*lexer);
 *          hlog("Token popped by lexer in compound_list", ERR_LOG, NULL);
 *          token = lexer_peek(*lexer);
 *      }
 *
 *      parser_status = and_or(lexer, ast);
 *      if (parser_status != PARSER_OK)
 *          return parser_status
 *
 *      token = lexer_peek(*lexer);
 *      if (token.type == TOKEN_SEMICOLON)
 *      {
 *          token = lexer_pop(*lexer);
 *          hlog("Token popped by lexer in compound_list", ERR_LOG, NULL);
 *      }
 *
 *      token = lexer_peek(*lexer);
 *      while (token.type == TOKEN_BACKSLASHN)
 *      {
 *          token = lexer_pop(*lexer);
 *          hlog("Token popped by lexer in compound_list", ERR_LOG, NULL);
 *          token = lexer_peek(*lexer);
 *      }
 *
 *      token = lexer_peek(*lexer);
 *      if (token.type == TOKEN_WORD)
 *          return and_or(lexer, ast);
 *      return PARSER_OK;
 * }
 */

enum parser_status compound_list(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    struct ast_node *ast_simple_command = ast_create(NODE_SIMPLE_COMMAND, NULL);

    enum parser_status parser_status = PARSER_OK;

    parser_status = and_or(lexer, &ast_simple_command);
    if (parser_status != PARSER_OK)
        return parser_status;
    ast_add_node(ast, ast_simple_command);

    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_SEMICOLON)
        token = lexer_pop(*lexer);

    token = lexer_peek(*lexer);
    while (token.type == TOKEN_BACKSLASHN)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
    }
    return PARSER_OK;
}

enum parser_status else_clause(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_ELSE)
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_else = ast_create(NODE_ELSE, NULL);
        ast_add_node(ast, ast_else);

        // hlog("ADD NODE_ELSE in else_clause", ERR_LOG, NULL);

        return compound_list(lexer, ast);
    }
    else if (token.type == TOKEN_ELIF)
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_elif = ast_create(NODE_ELIF, NULL);
        ast_add_node(ast, ast_elif);

        // hlog("ADD NODE_ELIF in else_clause", ERR_LOG, NULL);

        parser_status = compound_list(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;

        token = lexer_peek(*lexer);
        if (token.type != TOKEN_THEN)
            return PARSER_UNEXPECTED_TOKEN;

        token = lexer_pop(*lexer);
        struct ast_node *ast_then = ast_create(NODE_THEN, NULL);
        ast_add_node(ast, ast_then);

        // hlog("ADD NODE_THEN in else_clause", ERR_LOG, NULL);

        parser_status = compound_list(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;

        token = lexer_peek(*lexer);
        if (token.type == TOKEN_ELSE || token.type == TOKEN_ELIF)
            return else_clause(lexer, ast);
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status rule_if(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    struct token token = lexer_peek(*lexer);
    if (token.type != TOKEN_IF)
        return PARSER_UNEXPECTED_TOKEN;

    token = lexer_pop(*lexer);
    struct ast_node *ast_if = ast_create(NODE_IF, NULL);
    ast_add_node(ast, ast_if);

    // hlog("ADDED NODE_IF in rule_if", ERR_LOG, NULL);

    parser_status = compound_list(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);
    if (token.type != TOKEN_THEN)
        return PARSER_UNEXPECTED_TOKEN;

    token = lexer_pop(*lexer);
    struct ast_node *ast_then = ast_create(NODE_THEN, NULL);
    ast_add_node(ast, ast_then);

    // hlog("ADDED NODE_THEN in rule_if", ERR_LOG, NULL);

    parser_status = compound_list(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    token = lexer_peek(*lexer);
    if (token.type == TOKEN_ELSE || token.type == TOKEN_ELIF)
    {
        parser_status = else_clause(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
    }
    token = lexer_peek(*lexer);
    if (token.type == TOKEN_FI)
    {
        token = lexer_pop(*lexer);
        struct ast_node *ast_fi = ast_create(NODE_FI, NULL);
        ast_add_node(ast, ast_fi);

        // hlog("ADDED NODE_FI in rule_if", ERR_LOG, NULL);

        return PARSER_OK;
    }
    else
        return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status shell_command(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    return rule_if(lexer, ast);
}

enum parser_status command(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;


    struct token token = lexer_peek(*lexer);
    if (token.type == TOKEN_ERROR || token.type == TOKEN_END_OF_INPUT)
        return PARSER_UNEXPECTED_TOKEN;
    else if (token.type == TOKEN_IF)
        return shell_command(lexer, ast);
    else
        return simple_command(lexer, ast);
}

enum parser_status pipeline(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    return command(lexer, ast);
}

enum parser_status and_or(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    return pipeline(lexer, ast);
}

enum parser_status list(struct lexer **lexer, struct ast_node **ast)
{
    if (!(*lexer))
        return PARSER_LEXER_NULL;
    if (!(*ast))
        return PARSER_AST_NULL;

    enum parser_status parser_status = PARSER_OK;

    parser_status = and_or(lexer, ast);
    if (parser_status != PARSER_OK)
        return parser_status;

    struct token token = lexer_peek(*lexer);

    while (token.type == TOKEN_SEMICOLON)
    {
        token = lexer_pop(*lexer);
        token = lexer_peek(*lexer);
        if (token.type == TOKEN_WORD)
        {
            if ((*ast)->type == NODE_ROOT)
            {
                struct ast_node *ast_list = ast_create(NODE_LIST, NULL);
                ast_add_node(&ast_list, *ast);
                *ast = ast_list;
            }
            parser_status = and_or(lexer, ast);
            if (parser_status != PARSER_OK)
                return parser_status;
        }
        token = lexer_peek(*lexer);
    }
    if (token.type == TOKEN_ERROR)
        return PARSER_UNEXPECTED_TOKEN;
    return PARSER_OK;

    /*switch(token.type)
    {
    case TOKEN_SEMICOLON:
        token = lexer_pop(*lexer);
        hlog("Token popped by lexer in list", ERR_LOG, NULL);
        parser_status = and_or(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
        break;
    default:
        if (token.type == TOKEN_ERROR || token.type == TOKEN_END_OF_INPUT)
            return PARSER_UNEXPECTED_TOKEN;
        parser_status = and_or(lexer, ast);
        if (parser_status != PARSER_OK)
            return parser_status;
            break;
    }
    if (token.type != TOKEN_SEMICOLON)
        return PARSER_UNEXPECTED_TOKEN;
    return PARSER_OK;*/
}

struct ast_node *input(struct lexer **lexer, struct ast_node **ast)
{
    if (!lexer || !(*lexer))
        return parser_exit(PARSER_LEXER_NULL, ast);
    if (!(*ast))
        return parser_exit(PARSER_AST_NULL, ast);

    enum parser_status parser_status = PARSER_OK;
    struct token token = lexer_peek(*lexer);

    switch (token.type)
    {
    case TOKEN_END_OF_INPUT:
        token = lexer_pop(*lexer);
        break;
    case TOKEN_BACKSLASHN:
        token = lexer_pop(*lexer);
        break;
    default:
        if (token.type == TOKEN_WORD || token.type == TOKEN_IF || token.type == TOKEN_ELSE || token.type == TOKEN_ELIF)
        {
            parser_status = list(lexer, ast);
            if (parser_status != PARSER_OK)
                return parser_exit(parser_status, ast);
            token = lexer_peek(*lexer);
            if (token.type != TOKEN_BACKSLASHN
                && token.type != TOKEN_END_OF_INPUT)
                return parser_exit(PARSER_UNEXPECTED_TOKEN, ast);
            token = lexer_pop(*lexer);
        }
        else
            return parser_exit(PARSER_UNEXPECTED_TOKEN, ast);
        break;
    }
    return parser_exit(PARSER_OK, ast);
}
