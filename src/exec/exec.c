#include "exec.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../builtins/builtins.h"
#include "../pretty_printer/pretty_printer.h"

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

int exec_simple_command(struct ast_node *ast)
{
    pretty_print(ast);
    if (is_builtin(ast->children[0]->value))
        return (exec_builtin(ast));
    else
        return (exec_extern_command(ast));
}

int exec_pipeline(struct ast_node *ast)
{
    hlog("Exec pipeline", 0, NULL);
    pretty_print(ast);
    return (exec(ast->children[0]));
}

int exec_list(struct ast_node *ast)
{
    int ret = 1;
    for (size_t i = 0; i < ast->children_count; i++)
        ret = exec_pipeline(ast->children[i]);
    return (ret);
}

int exec_if(struct ast_node *ast)
{
    if (exec(ast->children[1]) == 0)
    {
        return (exec(ast->children[3]));
    }
    size_t i;
    for (i = 4; i < ast->children_count && ast->children[i]->type == NODE_ELIF; i+= 4)
    {
        if  (exec(ast->children[i + 1]) == 0)
            return (exec(ast->children[i + 3]));
    }
    if (i < ast->children_count && ast->children[i]->type == NODE_ELSE)
    {
        return (exec(ast->children[i + 1]));
    }
    return (0);
}

int exec(struct ast_node *ast)
{
	if (ast == NULL)
        return (hlog("AST is NULL\n", 2, NULL), 2);
    if (ast->type == NODE_SIMPLE_COMMAND)
        return (exec_simple_command(ast));
    else if (ast->type == NODE_LIST)
        return (exec_list(ast));
    else if (ast->type == NODE_PIPELINE)
        return (exec_pipeline(ast));
    else if (ast->type == NODE_RULE_IF)
        return (exec_if(ast));
    else if (ast->type == NODE_ROOT)
        return (exec(ast->children[0]));
    else
        hlog("Cant handle other node type for the moment\n", 2, NULL);
    return (2);
}
