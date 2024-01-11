#include "exec.h"

#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int exec(struct ast_node *ast)
{
    if (ast.type == NODE_SIMPLE_COMMAND)
    {
        struct simple_command cmd = ast.value;
        char **command = malloc(sizeof(char *) * ast.children_count);
        for (int i = 0; i < ast.children_count; i++)
            command[i] = ast.children[i];
        int pid = fork();
        if (pid == 0)
        {
            execvp(command[0], command);
        }
        else
        {
            int status;
            waitpid(pid, &status, 0);
            return (WEXITSTATUS(status));
        }
    }
    else
    {
        hlog("Cant handle other node type for the moment\n", "exec", 11, 2);
    }
    hlog("Very strange error\n", "exec", 11, 2);
    return (0);
}