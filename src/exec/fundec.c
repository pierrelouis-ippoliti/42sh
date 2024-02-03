#define _POSIX_C_SOURCE 200809L

#include "exec.h"

int is_func(char *cmd)
{
    if (cmd == NULL)
    {
        return (0);
        hlog("Error func is NULL", 2, NULL);
    }

    for (size_t i = g_42sh->func_ast->children_count; i != 0; i--)
        if (g_42sh->func_ast->children[i - 1])
        {
            if (strcmp(cmd, g_42sh->func_ast->children[i - 1]->value) == 0)
                return i;
        }
    return (0);
}

int exec_func(struct ast_node *ast)
{
    int func = is_func(ast->children[0]->value);
    return exec(g_42sh->func_ast->children[func - 1]->children[0]);
}
