#ifndef EXEC_H
#define EXEC_H

#include <unistd.h>

#include "../ast/ast.h"
#include "../err/err.h"
#include "../parser/parser.h"
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

#include "../builtins/builtins.h"
#include "../pretty_printer/pretty_printer.h"
#include "../hmap/hmap.h"

struct redir
{
    int fd;
    int dup;
    enum redirection_type type;
    char *filename;
};

int exec(struct ast_node *ast);
char **get_args(struct ast_node *ast);
int is_builtin(char *cmd);
int exec_extern_command(struct ast_node *ast);
int exec_builtin(struct ast_node *ast);
int exec_simple_command(struct ast_node *ast);
int exec_list(struct ast_node *ast);
int exec_if(struct ast_node *ast);
int exec_pipeline(struct ast_node *ast);

#endif /* EXEC_H */
