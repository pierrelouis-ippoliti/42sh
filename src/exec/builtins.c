#include "exec.h"

int exec_builtin(struct ast_node *ast)
{
    char **args = get_args(ast);
    int ret = 1;
    if (strcmp(args[0], "echo") == 0)
        ret = echo(args);
    else if (strcmp(args[0], "true") == 0)
        ret = 0;
    else if (strcmp(args[0], "false") == 0)
        ret = 1;
    else if (strcmp(args[0], "exit") == 0)
        exit_builtin(args);
    else if (strcmp(args[0], "cd") == 0)
        return (cd(args));
    else
        hlog("Unkown Builtin", 2, NULL);
    return (ret);
}

int is_builtin(char *cmd)
{
    if (cmd == NULL)
        hlog("Error cmd is NULL", 2, NULL);
    if (strcmp(cmd, "echo") == 0)
        return (1);
    if (strcmp(cmd, "exit") == 0)
        return (1);
    else if (strcmp(cmd, "true") == 0)
        return (1);
    else if (strcmp(cmd, "false") == 0)
        return (1);
    else if (strcmp(cmd, "cd") == 0)
        return (1);
    return (0);
}
