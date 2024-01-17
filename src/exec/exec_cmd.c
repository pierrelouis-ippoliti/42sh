#include "exec.h"

char **get_args(struct ast_node *ast)
{
    char **res = hmalloc(sizeof(char *) * (ast->children_count + 1));
    for (size_t i = 0; i < ast->children_count; i++)
    {
        if (ast->children[i]->type == NODE_WORD)
            res[i] = ast->children[i]->value;
    }
    res[ast->children_count] = NULL;
    return (res);
}

int exec_extern_command(struct ast_node *ast)
{
    int pid = fork();
    if (pid == 0)
    {
        char **args = get_args(ast);
        if (execvp(args[0], args) == -1)
        {
            if (errno == ENOENT)
                exit(127);
        }
        exit(1);
    }
    else if (pid == -1)
        hlog("Fork failed\n", 2, NULL);
    else
    {
        int status;
        waitpid(pid, &status, 0);
        return (WEXITSTATUS(status));
    }
    return 2;
}
