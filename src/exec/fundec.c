#define _POSIX_C_SOURCE 200809L

#include "exec.h"

int is_func(char *cmd)
{
    if (cmd == NULL)
    {
        return (0);
        hlog("Error func is NULL", 2, NULL);
    }

    for (size_t i = 0; i < g_42sh->func_ast->children_count; i++)
        if (g_42sh->func_ast->children[i]
            && (strcmp(cmd, g_42sh->func_ast->children[i]->value) == 0))
            return i + 1;
    return (0);
}

int exec_func(struct ast_node *ast)
{
    int func = is_func(ast->children[0]->value);
    hlog("PASS HERE", ERR_ERROR, NULL);
    return exec(g_42sh->func_ast->children[func]->children[0]);
}
