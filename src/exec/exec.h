#ifndef EXEC_H
#define EXEC_H

#include <unistd.h>

#include "../ast/ast.h"
#include "../err/err.h"
#include "../parser/parser.h"

struct redir
{
    int fd;
    int dup;
    enum redirection_type type;
    char *filename;
};

int exec(struct ast_node *ast);

#endif /* EXEC_H */
