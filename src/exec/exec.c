#include "exec.h"

#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int is_builtin(char *cmd)
{
	if (strcmp(cmd, "echo") == 0)
		return (1);
	else if (strcmp(cmd, "true") == 0)
		return (1);
	else if (strcmp(cmd, "false") == 0)
		return (1);
	return (0);
}

int exec_simple_command(struct ast_node *ast)
{
    int pid = fork();
    if (pid == 0)
    {
    	char **command = malloc(sizeof(char *) * (ast->children_count + 1));
	    for (size_t i = 0; i < ast->children_count; i++)
	        command[i] = ast->children[i]->value;
	    command[ast->children_count] = NULL;
        if (execvp(command[0], command) == -1)
            hlog("Execvp failed\n", 2, NULL);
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

int exec(struct ast_node *ast)
{
	if (ast == NULL)
        return (hlog("AST is NULL\n", 2, NULL), 1);
    if (ast->type == NODE_SIMPLE_COMMAND)
        exec_simple_command(ast);
    else
        hlog("Cant handle other node type for the moment\n", 2, NULL);
    return (1);
}
