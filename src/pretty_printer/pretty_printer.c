#include "pretty_printer.h"

#include <stdio.h>

#include "../ast/ast.h"
#include "../err/err.h"

char *tab[] = { [NODE_PIPELINE] = "pipeline",
                [NODE_IF] = "if",
                [NODE_ELIF] = "elif",
                [NODE_ELSE] = "else",
                [NODE_THEN] = "then",
                [NODE_FI] = "fi",
				[NODE_ROOT] = "root",
                [NODE_LIST] = "list",
                [NODE_SEMICOLON] = ";",
                [NODE_BACKSLASHN] = "\\n",
                [NODE_SIMPLE_COMMAND] = "simple_command" };

static void _pretty_print(struct ast_node *ast, int level)
{
    if (!ast)
        return;
    for (int i = 0; i < (level * 2); i++)
        printf(" ");
    if (ast->type == NODE_WORD)
        printf("%s\n", (char *)ast->value);
    else
    {
        printf("%s\n", tab[ast->type]);
        for (size_t i = 0; i < ast->children_count; i++)
        {
            _pretty_print(ast->children[i], level + 2);
        }
    }
}

void pretty_print(struct ast_node *ast)
{
    _pretty_print(ast, 0);
}
