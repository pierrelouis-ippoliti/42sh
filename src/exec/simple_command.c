#include "exec.h"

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
            (*rd)->dupped = -1;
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
        }
    }
    return save;
}

int init_redir(struct redir *redir)
{
    if (redir)
    {
        int outin = STDIN_FILENO;
        if (redir->type == REDIR_OUTPUT || redir->type == REDIR_DUP_OUTPUT
            || redir->type == REDIR_NOCLOBBER
            || redir->type == REDIR_CONCA_OUTPUT
            || redir->type == REDIR_READ_WRITE)
        {
            outin = redir->fd;
        }
        redir->dup = dup(outin);
        int flags = O_CREAT | O_TRUNC | O_RDONLY;
        if (redir->type == REDIR_OUTPUT || redir->type == REDIR_NOCLOBBER)
            flags = O_CREAT | O_TRUNC | O_WRONLY;
        else if (redir->type == REDIR_CONCA_OUTPUT)
            flags = O_APPEND | O_CREAT | O_WRONLY;
        else if (redir->type == REDIR_INPUT)
            flags = O_RDONLY;
        else if (redir->type == REDIR_READ_WRITE)
            flags = O_CREAT | O_TRUNC | O_RDWR;
        if (redir->type != REDIR_DUP_OUTPUT && redir->type != REDIR_DUP_INPUT)
        {
            int fd = open(redir->filename, flags, 0644);
            if (fd == -1)
                return 0;
            fcntl(fd, F_SETFD, FD_CLOEXEC);
            if (dup2(fd, outin) == -1)
                return 0;
        }
        else
        {
            int fd_no = atoi(redir->filename);
            redir->dupped = dup(fd_no);
            if (redir->dupped == -1)
                return 0;
            fcntl(redir->dupped, F_SETFD, FD_CLOEXEC);
            if (dup2(redir->dupped, outin) == -1)
                return 0;
        }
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
        if (redir->type == REDIR_OUTPUT || redir->type == REDIR_DUP_OUTPUT
            || redir->type == REDIR_NOCLOBBER
            || redir->type == REDIR_CONCA_OUTPUT
            || redir->type == REDIR_READ_WRITE)
        {
            inout = stdout;
            outin = redir->fd;
        }
        fflush(inout);
        if (redir->type == REDIR_DUP_OUTPUT || redir->type == REDIR_DUP_INPUT)
        {
            close(redir->dupped);
        }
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
        if (status[c] == 0)
        {
            hlog("Error with redirect", ERR_ERROR, NULL);
            return (1);
        }
        c++;
    }
    //    printf("is_builtin: %d\n", is_builtin(ast->children[0]->value));
    if (is_builtin(ast->children[0]->value))
        status_code = exec_builtin(ast);
    else if (is_func(ast->children[0]->value))
        status_code = exec_func(ast);
    else
        status_code = exec_extern_command(ast);
    for (size_t i = c; i > 0; i--)
    {
        if (status[c])
        {
            clear_redir(red[c]);
        }
    }
    hfree(red);
    hfree(status);
    return status_code;
}
