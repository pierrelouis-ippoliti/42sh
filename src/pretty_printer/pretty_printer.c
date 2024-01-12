#include "pretty_printer.h"

char tab[] = 
{
    [NODE_PIPELINE] = "pipeline",
    [NODE_IF] = "if",
    [NODE_ELIF] = "elif",
    [NODE_ELSE] = "else",
    [NODE_FI] = "fi",
    [NODE_SEMICOLON] = ";",
    [NODE_BACKSLASHN] = "backslashn"

};

static void _pretty_print(struct ast_node *ast, int level)
{
    for (int i = 0; i < level; i++)
        printf(" ");
    if (ast->type == NODE_WORD) 
        printf("%s\n", ast->value);
    else
    {
        printf("%s\n", tab[ast->type]);
        for (int i = 0; i < ast->children_count; i++)
        {
            _pretty_print(ast->children[i], 2);
        }
    }
}

void pretty_print(struct ast_node *ast)
{
    _pretty_print(ast, 0);
}

