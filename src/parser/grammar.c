#include "parser.h"
#include "../lexer/lexer.h"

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
 *        {'\n'} and_or { ( ';' | '&' | '\n' ) {'\n'} and_or } [ ';' | '&' ] {'\n'} ;
 *
 *    rule_for = 'for' WORD ( [';'] | [ {'\n'} 'in' { WORD } ( ';' | '\n' ) ] ) {'\n'} 'do' compound_list 'done' ;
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

/* static struct simple_command *simple_command_init(struct token token)
 * {
 *      struct simple_command *simple_command = malloc(sizeof(struct simple_command));
 *      if (!simple_command)
 *          return NULL;

 *      return simple_command;
 * }
 */

/*static struct element *element_init(struct token token)
{
    struct element *element = malloc(sizeof(struct element));
    if (!element)
        return NULL;

    return element;
}*/

void element(struct lexer *lexer, struct ast *ast)
{
    if (!lexer || !ast)
        return;

    struct token token = lexer_peek(lexer);
    if (token.type != TOKEN_WORD)
        wrong_look_ahead(lexer, "element");

    token = lexer_pop(lexer);
    // ADD TOKEN TO AST
}

void simple_command(struct lexer *lexer, struct ast *ast)
{
    if (!lexer || !ast)
        return;

    struct token token = lexer_peek(lexer);
    if (token.type != TOKEN_WORD)
        wrong_look_ahead(lexer, "simple_command");
    token = lexer_pop(lexer);
    // ADD TOKEN TO AST

    token = lexer_peek(lexer);
    while (token.type == TOKEN_WORD)
    {
        element(lexer, ast);
        token = lexer_peek(lexer);
    }
    if (token.type == TOKEN_ERROR)
        wrong_look_ahead(lexer, "simple_command");
}

/* void compound_list(struct lexer *lexer, struct ast *ast)
 * {
 *      if (!lexer || !ast)
 *          return;
 *
 *      struct token token = lexer_peek(lexer);
 *      while (token.type == TOKEN_BACKSLASHN)
 *      {
 *          token = lexer_pop(lexer);
 *          token = lexer_peek(lexer);
 *      }
 *
 *      and_or(lexer, ast);
 *
 *      token = lexer_peek(lexer);
 *      if (token.type == TOKEN_SEMICOLON)
 *          token = lexer_pop(lexer);
 *
 *      token = lexer_peek(lexer);
 *      while (token.type == TOKEN_BACKSLASHN)
 *      {
 *          token = lexer_pop(lexer);
 *          token = lexer_peek(lexer);
 *      }
 *
 *      token = lexer_peek(lexer);
 *      if (token.type == TOKEN_WORD)
 *          and_or(lexer, ast);
 * }
 */

/* void else_clause(struct lexer *lexer, struct ast *ast)
 * {
 *      if (!lexer || !ast)
 *          return;
 *
 *      struct token token = lexer_peek(lexer);
 *      if (token.type == TOKEN_ELSE)
 *      {
 *          token = lexer_pop(lexer);
 *          compound_list(lexer, ast);
 *      }
 *      else if (token.type == TOKEN_ELIF)
 *      {
 *          token = lexer_pop(lexer);
 *          compound_list(lexer, ast);
 *
 *          token = lexer_peek(lexer);
 *          if (token.type != TOKEN_THEN)
 *              return wrong_look_ahead(lexer, "else_clause");
 *          token = lexer_pop(lexer);
 *          compound_list(lexer, ast);
 *
 *          token = lexer_peek(lexer);
 *          if (token.type == TOKEN_ELSE || token.type == TOKEN_ELIF)
 *              else_clause(lexer, ast);
 *      }
 * }
 */

/* void rule_if(struct lexer *lexer, struct ast *ast)
 * {
 *      if (!lexer || !ast)
 *          return;
 *
 *      struct token token = lexer_peek(lexer);
 *      if (token.type != TOKEN_IF)
 *          return wrong_look_ahead(lexer, "rule_if");
 *      token = lexer_pop(lexer);
 *      compound_list(lexer, ast);
 *
 *      token = lexer_peek(lexer, ast);
 *      if (token.type != TOKEN_THEN)
 *          return wrong_look_ahead(lexer, "rule_if");
 *      token = lexer_pop(lexer);
 *      compound_list(lexer, ast);
 *
 *      token = lexer_peek(lexer, ast);
 *      if (token.type == TOKEN_ELSE || token.type == TOKEN_ELIF)
 *          else_clause(lexer, ast);
 *      else if (token.type == TOKEN_FI)
 *          token = lexer_pop(lexer, ast);
 *      else
 *          return wrong_look_ahead(lexer, "rule_if");
 * }
 */

/* void shell_command(struct lexer *lexer, struct ast *ast)
 * {
 *      if (!lexer || !ast)
 *          return;
 *
 *      rule_if(lexer, ast);
 * }
 */

void command(struct lexer *lexer, struct ast *ast)
{
    if (!lexer || !ast)
        return;

    simple_command(lexer, ast);

    /* struct token token = lexer_peek(lexer);
     * if (token.type == TOKEN_ERROR || token.type == TOKEN_END_OF_INPUT)
     *      return wrong_look_ahead(lexer, "command");
     * else if (token.type == TOKEN_IF)
     *      shell_command(lexer, ast);
     * else
     *      simple_command(lexer, ast);
     */
}

void pipeline(struct lexer *lexer, struct ast *ast)
{
    if (!lexer || !ast)
        return;

    command(lexer, ast);
}

void and_or(struct lexer *lexer, struct ast *ast)
{
    if (!lexer || !ast)
        return;

    pipeline(lexer, ast);
}

void list(struct lexer *lexer, struct ast *ast)
{
    if (!lexer || !ast)
        return;

    and_or(lexer, ast);
    /*
     * struct token token = lexer_peek(lexer);
     * switch(token.type)
     * {
     * case TOKEN_SEMICOLON:
     * {
     *      token = lexer_pop(lexer);
     *      and_or(lexer, ast);
     *      break;
     * }
     * default:
     * {
     *      if (token.type == TOKEN_ERROR || token.type == TOKEN_END_OF_INPUT)
     *          return wrong_look_ahead(lexer, "list");
     *      and_or(lexer, ast);
     * }
     * }
     * if (token.type != TOKEN_SEMICOLON)
     *      return wrong_look_ahead(lexer, "list");
    */
}

void input(struct lexer *lexer, struct ast *ast)
{
    if (!lexer || !ast)
        return;

    struct token token = lexer_peek(lexer);

    switch(token.type)
    {
    case TOKEN_END_OF_INPUT:
    {
        token = lexer_pop(lexer);
        break;
    }
    case TOKEN_BACKSLASHN:
    {
        token = lexer_pop(lexer);
        break;
    }
    default:
    {
        if (token.type == TOKEN_WORD)
        {
            list(lexer, ast);
            token = lexer_peek(lexer);
            if (token.type != TOKEN_BACKSLASHN || token.type != TOKEN_END_OF_INPUT)
                wrong_look_ahead(lexer, "input");
            token = lexer_pop(lexer);
        }
        else
            wrong_look_ahead(lexer, "input");
        break;
    }
    }
}
