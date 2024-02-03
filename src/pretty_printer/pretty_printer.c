#include "pretty_printer.h"

#include <stdio.h>

#include "../ast/ast.h"
#include "../err/err.h"

char *tab[] = { [NODE_PIPELINE] = "pipeline",
                [NODE_AND_IF] = "&&",
                [NODE_OR_IF] = "||",
                [NODE_IF] = "if",
                [NODE_ELIF] = "elif",
                [NODE_ELSE] = "else",
                [NODE_THEN] = "then",
                [NODE_AND_OR] = "&& ||",
                [NODE_FI] = "fi",
                [NODE_ROOT] = "root",
                [NODE_NEGATION] = "negation",
                [NODE_COMMAND] = "command",
                [NODE_FUNDEF] = "funcdef",
                [NODE_RULE_IF] = "rule_if",
                [NODE_LIST] = "list",
                [NODE_SEMICOLON] = ";",
                [NODE_REDIRECTION] = "redirection",
                [NODE_BACKSLASHN] = "\\n",
                [NODE_SHELL_COMMAND] = "shell_command",
                [NODE_SIMPLE_COMMAND] = "simple_command",
                [NODE_COMPOUND_LIST] = "compound_list",
                [NODE_WHILE] = "while",
                [NODE_DO] = "do",
                [NODE_DONE] = "done",
                [NODE_UNTIL] = "until",
                [NODE_FOR] = "for",
                [NODE_IN] = "in",
                [NODE_INPUT] = "input",
                [NODE_RULE_WHILE] = "rule_while",
                [NODE_RULE_FOR] = "rule_for",
                [NODE_RULE_UNTIL] = "rule_until" };

static void _pretty_print(struct ast_node *ast, int level)
{
    if (!ast)
        return;
    for (int i = 0; i < (level * 2); i++)
        printf(" ");
    if (ast->type == NODE_WORD)
        printf("\033[1;33m[word = \033[0m%s\033[1;33m]\n\033[0m",
               (char *)ast->value);
    else if (ast->type == NODE_IONUMBER)
    {
        int ionumber = *((int *)ast->value);
        printf("\033[1;34m[ionumber = \033[0m%d\033[1;34m]\n\033[0m", ionumber);
    }
    /*else if (ast->type == NODE_AND_OR)
    {
        short type = *((int *)ast->value);
        if (type == 0)
            printf("\033[1;34m[&&]\n\033[0m");
        else
            printf("\033[1;34m[||]\n\033[0m");
        for (size_t i = 0; i < ast->children_count; i++)
        {
            if (ast->children[i])
                _pretty_print(ast->children[i], level + 2);
        }
    }*/
    else if (ast->type == NODE_REDIRECTION)
    {
        enum redirection_type redir = *((enum redirection_type *)ast->value);
        printf("\033[1;35m[redir = \033[0m%s\033[1;35m]\n\033[0m",
               REDIRS[redir]);
        for (size_t i = 0; i < ast->children_count; i++)
        {
            if (ast->children[i])
                _pretty_print(ast->children[i], level + 2);
        }
    }
    else
    {
        printf("\033[1;35m[%s]\n\033[0m", tab[ast->type]);
        for (size_t i = 0; i < ast->children_count; i++)
        {
            if (ast->children[i])
                _pretty_print(ast->children[i], level + 2);
        }
    }
}

void pretty_print(struct ast_node *ast)
{
    printf("\033[1;31m===================[\033[1;36mPRETTY "
           "PRINT\033[1;31m]===================\033[0m\n\n");
    _pretty_print(ast, 0);
    printf("\n\033[1;31m===================[\033[1;36mPRETTY "
           "PRINT\033[1;31m]===================\033[0m\n");
}
