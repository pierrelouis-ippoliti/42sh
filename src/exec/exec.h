#ifndef EXEC_H
#define EXEC_H

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../ast/ast.h"
#include "../builtins/builtins.h"
#include "../err/err.h"
#include "../hmap/hmap.h"
#include "../pretty_printer/pretty_printer.h"

struct redir
{
    int fd;
    int dup;
    int dupped;
    enum redirection_type type;
    char *filename;
};

int exec(struct ast_node *ast);
char **get_args(struct ast_node *ast);
int is_builtin(char *cmd);
int is_func(char *cmd);
int exec_extern_command(struct ast_node *ast);
int exec_builtin(struct ast_node *ast);
int exec_compound_list(struct ast_node *ast);
int exec_simple_command(struct ast_node *ast);
int exec_list(struct ast_node *ast);
int exec_if(struct ast_node *ast);
int exec_while(struct ast_node *ast);
int exec_until(struct ast_node *ast);
int exec_for(struct ast_node *ast);
int exec_pipeline(struct ast_node *ast);
int exec_negation(struct ast_node *ast);
int exec_and_or(struct ast_node *ast);
int exec_func(struct ast_node *ast);

#endif /* EXEC_H */
