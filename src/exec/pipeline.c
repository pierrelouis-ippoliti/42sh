#include "exec.h"

int wait_exec(int *pids, size_t len)
{
    int status;

    size_t i;
    for (i = 0; i < len; i++)
        waitpid(pids[i], &status, 0);
    if (WIFEXITED(status))
        return (WEXITSTATUS(status));
    return (1);
}

int exec_redirect_pipe(struct ast_node *ast, int previous_fd, int fd[2],
                       int last)
{
    if (previous_fd != 0)
    {
        dup2(previous_fd, 0);
        close(previous_fd);
    }
    if (!last)
    {
        close(fd[0]);
        dup2(fd[1], 1);
        close(fd[1]);
    }
    int ret = exec(ast);
    exit(ret);
}

int exec_pipeline(struct ast_node *ast)
{
    int *pids = hmalloc(sizeof(int) * ast->children_count);
    int fd[2];
    int ret = 0;
    int previous_fd = 0;

    if (ast->children_count == 1
        && ast->children[0]->type == NODE_SIMPLE_COMMAND
        && is_builtin(ast->children[0]->children[0]->value))
        return (exec_simple_command(ast->children[0]));
    pids[0] = 0;
    pids[ast->children_count - 1] = 1;
    for (size_t i = 0; i < ast->children_count; i++)
    {
        if (i != ast->children_count - 1)
            ret = pipe(fd);
        if (ret == -1)
            hlog("Pipe failed", 2, NULL);
        ret = fork();
        if (ret == -1)
            hlog("Fork failed", 2, NULL);
        if (ret == 0)
            exec_redirect_pipe(ast->children[i], previous_fd, fd,
                               i == ast->children_count - 1);
        pids[i] = ret;
        if (i != ast->children_count - 1)
            close(fd[1]);
        if (previous_fd != 0)
            close(previous_fd);
        previous_fd = fd[0];
    }
    g_42sh->last_exit_status = wait_exec(pids, ast->children_count);
    return (g_42sh->last_exit_status);
}
