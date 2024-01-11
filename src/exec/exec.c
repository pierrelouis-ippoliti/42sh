#include "exec.h"

#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int exec_simple_command(struct ast_node *ast)
{
    struct simple_command cmd = ast.value;
    char **command = malloc(sizeof(char *) * ast.children_count);
    for (int i = 0; i < ast.children_count; i++)
        command[i] = ast.children[i];
    int pid = fork();
    if (pid == 0)
    {
        if (!execvp(command[0], command) == -1)
            hlog("Execvp failed\n", "exec_simple_command", 17, 3);
        exit(1);
    }
    else if (pid == -1)
        hlog("Fork failed\n", "exec_simple_command", 14, 3);
    else
    {
        int status;
        waitpid(pid, &status, 0);
        return (WEXITSTATUS(status));
    }
}

int exec(struct ast_node *ast)
{
    if (ast.type == NODE_SIMPLE_COMMAND)
        exec_simple_command(ast);
    else
        hlog("Cant handle other node type for the moment\n", "exec", 11, 2);
    return (1);
}