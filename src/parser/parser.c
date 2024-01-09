#include "parser.h"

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

/*struct ast *parse(struct lexer *lexer)
{
    if (!lexer)
        return NULL;
}*/

int tester(void)
{
	return (0);
}
