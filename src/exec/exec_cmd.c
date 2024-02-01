#include "exec.h"

char **get_args(struct ast_node *ast)
{
    char **res = hmalloc(sizeof(char *) * (ast->children_count + 1));
    size_t k = 0;
    for (size_t i = 0; i < ast->children_count; i++)
    {
        if (ast->children[i]->type == NODE_WORD)
        {
            res[k] = ast->children[i]->value;
            k++;
        }
    }
    res[k] = NULL;
    return (res);
}

int exec_extern_command(struct ast_node *ast)
{
    int pid = fork();
    char **args = get_args(ast);
    if (pid == 0)
    {
        int st = execvp(args[0], args);
        if (st == -1 && (errno == EACCES || errno == ENOENT))
        {
            _exit(127);
        }
        _exit(1);
    }
    else if (pid == -1)
        hlog("Fork failed\n", 2, NULL);
    else
    {
        int status;
        waitpid(pid, &status, 0);
        int code = WEXITSTATUS(status);
        if (code == 127)
            hlog("%s: command not found", ERR_ERROR, args[0]);
        return (code);
    }
    return 2;
}
