#include "exec.h"

#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "../builtins/builtins.h"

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

char **get_args(struct ast_node *ast)
{
    char **res = malloc(sizeof(char *) * (ast->children_count + 1));
	for (size_t i = 0; i < ast->children_count; i++)
	    res[i] = ast->children[i]->value;
	res[ast->children_count] = NULL;
    return (res);
}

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
    else
        hlog("Unkown Builtin", 2, NULL);
    return (free(args), ret);
}

int exec_extern_command(struct ast_node *ast)
{
    int pid = fork();
    if (pid == 0)
    {
<<<<<<< HEAD
        char **args = get_args(ast);
        if (execvp(args[0], args) == -1)
            hlog("Execvp '%s' failed: %s\n", 2, args[0], strerror(errno));
=======
        char **command = malloc(sizeof(char *) * (ast->children_count + 1));
        for (size_t i = 0; i < ast->children_count; i++)
            command[i] = ast->children[i]->value;
        command[ast->children_count] = NULL;
        if (execvp(command[0], command) == -1)
            hlog("Execvp failed\n", 2, NULL);
>>>>>>> origin/parser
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

int exec_simple_command(struct ast_node *ast)
{
    if (is_builtin(ast->children[0]->value))
        return (exec_builtin(ast));
    else
        return (exec_extern_command(ast));
}

int exec(struct ast_node *ast)
{
<<<<<<< HEAD
	if (ast == NULL)
        return (hlog("AST is NULL\n", 2, NULL), 2);
=======
    if (ast == NULL)
        return (hlog("AST is NULL\n", 2, NULL), 1);
>>>>>>> origin/parser
    if (ast->type == NODE_SIMPLE_COMMAND)
        return (exec_simple_command(ast));
    else
        hlog("Cant handle other node type for the moment\n", 2, NULL);
    return (3);
}
