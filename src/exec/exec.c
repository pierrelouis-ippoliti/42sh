#define _POSIX_C_SOURCE 200809L

#include "exec.h"

#include <errno.h>
#include <fcntl.h>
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

struct redir **has_redir(struct ast_node *ast)
{
    struct redir **rd = hcalloc(1024, sizeof(struct redir *));
    struct redir **save = rd;
    for (size_t i = 0; i < ast->children_count; i++)
    {
        if (ast->children[i] && ast->children[i]->type == NODE_REDIRECTION)
        {
            *rd = hmalloc(sizeof(struct redir));
            (*rd)->fd = 1;
            (*rd)->type = *((enum redirection_type *)ast->children[i]->value);
            struct ast_node *root = ast->children[i];
            for (size_t d = 0; d < root->children_count; d++)
            {
                if (root->children[d]
                    && root->children[d]->type == NODE_IONUMBER)
                {
                    (*rd)->fd = *((int *)root->children[d]->value);
                }
                else if (root->children[d]
                         && root->children[d]->type == NODE_WORD)
                {
                    (*rd)->filename = root->children[d]->value;
                }
            }
            rd++;
            break;
        }
    }
    return save;
}

char **get_args(struct ast_node *ast)
{
    char **res = malloc(sizeof(char *) * (ast->children_count + 1));
    size_t count = 0;
    for (size_t i = 0; i < ast->children_count; i++)
    {
        if (ast->children[i]->type == NODE_WORD)
        {
            res[count] = ast->children[i]->value;
            count++;
        }
    }
    res[count] = NULL;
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
            hlog("Execvp '%s' failed: %s\n", 2, args[0], strerror(errno));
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

int init_redir(struct redir *redir)
{
    if (redir)
    {
        int outin = STDIN_FILENO;
        if (redir->type == REDIR_OUTPUT || redir->type == REDIR_CONCA_OUTPUT)
        {
            outin = redir->fd;
        }
        redir->dup = dup(outin);
        int flags = O_CREAT | O_TRUNC | O_RDWR;
        if (redir->type == REDIR_CONCA_OUTPUT)
            flags = O_APPEND | O_CREAT | O_TRUNC | O_RDWR;
        int fd = open(redir->filename, flags, 0644);
        fcntl(fd, F_SETFD, FD_CLOEXEC);
        if (fd == -1)
            return 0;
        if (dup2(fd, outin) == -1)
            return 0;
        return 1;
    }
    return 0;
}

int clear_redir(struct redir *redir)
{
    if (redir)
    {
        FILE *inout = stdin;
        int outin = STDIN_FILENO;
        if (redir->type == REDIR_OUTPUT || redir->type == REDIR_CONCA_OUTPUT)
        {
            inout = stdout;
            outin = redir->fd;
        }
        fflush(inout);
        dup2(redir->dup, outin);
        close(redir->dup);
        hfree(redir);
        return 1;
    }
    return 0;
}

int exec_simple_command(struct ast_node *ast)
{
    int status_code = 0;
    int *status = hcalloc(1024, sizeof(int));
    struct redir **red = has_redir(ast);
    size_t c = 0;
    while (red && red[c])
    {
        status[c] = init_redir(red[c]);
        c++;
    }
    if (is_builtin(ast->children[0]->value))
        status_code = exec_builtin(ast);
    else
        status_code = exec_extern_command(ast);
    for (size_t i = c; i > 0; i--)
    {
        if (status[c])
            clear_redir(red[c]);
    }
    hfree(red);
    hfree(status);
    return status_code;
}

int exec_list(struct ast_node *ast)
{
    int ret = 1;
    for (size_t i = 0; i < ast->children_count; i++)
        ret = exec_simple_command(ast->children[i]);
    return (ret);
}

int exec_if(struct ast_node *ast)
{
    if (exec(ast->children[1]) == 0)
    {
        return (exec(ast->children[3]));
    }
    size_t i;
    for (i = 4; i < ast->children_count && ast->children[i]->type == NODE_ELIF;
         i += 4)
    {
        if (exec(ast->children[i + 1]) == 0)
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
    else if (ast->type == NODE_RULE_IF)
        return (exec_if(ast));
    else if (ast->type == NODE_ROOT)
        return (exec(ast->children[0]));
    else
        hlog("Cant handle other node type for the moment\n", 2, NULL);
    return (2);
}
