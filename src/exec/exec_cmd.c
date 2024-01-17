#include "exec.h"

char **get_args(struct ast_node *ast)
{
    char **res = malloc(sizeof(char *) * (ast->children_count + 1));
    for (size_t i = 0; i < ast->children_count; i++)
        res[i] = ast->children[i]->value;
    res[ast->children_count] = NULL;
    return (res);
}

int exec_extern_command(struct ast_node *ast)
{
    char **args = get_args(ast);
    if (execvp(args[0], args) == -1)
    {
        if (errno == ENOENT)
            exit(127);
    }
    exit(1);
    return (2);
}