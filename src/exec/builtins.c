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
    else if (strcmp(args[0], "export") == 0)
        return (export_builtin(args));
    else if (strcmp(args[0], "unset") == 0)
        return (unset_builtin(args));
    else if (strcmp(args[0], ".") == 0)
        return (dot(args));
    else
        hlog("Unkown Builtin", 2, NULL);
    return (ret);
}

int is_builtin(char *cmd)
{
    const char *bcmd[] = { "echo",   "exit",  "true", "false", "cd",
                           "export", "unset", ".",    NULL };

    if (cmd == NULL)
    {
        return (0);
        hlog("Error cmd is NULL", 2, NULL);
    }

    for (int i = 0; bcmd[i]; i++)
        if (strcmp(cmd, bcmd[i]) == 0)
        {
            // printf("cmd vaut %s", cmd);
            return (1);
        }
    return (0);
}
