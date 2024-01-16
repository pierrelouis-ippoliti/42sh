#include "exec.h"

int wait_exec(int *pids, size_t len)
{
    int status;

    size_t i;
    for (i = 0; i < len; i++)
        waitpid(pids[i], &status, 0);
//    hlog("i : %ld, status: %d", 0, i, WEXITSTATUS(status), NULL);
    if (WIFEXITED(status))
        return (WEXITSTATUS(status));
    return (1);
}

int exec_redirect_pipe(struct ast_node *ast, int previous_fd, int fd[2], int last)
{
//    hlog("%d: previous fd: %d", 0, i, previous_fd, NULL);
    if (previous_fd != 0)
    {
//        hlog("%d: dup2(previous_fd: %d, 0)", 0, i, previous_fd, NULL);
        dup2(previous_fd, 0);
//        hlog("%d: close(previous_fd)", 0, i, previous_fd, NULL);
        close(previous_fd);
    }
//    hlog("last: %d", 0, last, NULL);
    if (!last)
    {
//        hlog("%d: close(fd[0]: %d)", 0, i, fd[0], NULL);
        close(fd[0]);
//        hlog("%d dup2(fd[1]: %d, 1)", 0, i, fd[1], NULL);
        dup2(fd[1], 1);
//        hlog("%d: close(fd[1]: %d)", 0, i, fd[1], NULL);
        close(fd[1]);
    }
    int ret = exec(ast);
    exit(ret);
}

int exec_pipeline(struct ast_node *ast)
{
//    hlog("Exec pipeline", 1, NULL);

    int *pids = hmalloc(sizeof(int) * ast->children_count);
    int fd[2];
    int ret;
    int previous_fd = 0;

    pids[0] = 0;
    pids[ast->children_count - 1] = 1;
    for (size_t i = 0; i < ast->children_count; i++)
    {
//        hlog("Debut boucle: %ld / %ld", 1, i, ast->children_count, NULL);
        if (i != ast->children_count - 1)
            ret = pipe(fd);
        ret = fork();
        if (ret == 0)
            exec_redirect_pipe(ast->children[i], previous_fd, fd, i == ast->children_count - 1);
        pids[i] = ret;
        if (i != ast->children_count - 1)
            close(fd[1]);
        if (previous_fd != 0)
            close(previous_fd);
        previous_fd = fd[0];
    }
    return (wait_exec(pids, ast->children_count));
}
