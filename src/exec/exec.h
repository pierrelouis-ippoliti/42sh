#ifndef EXEC_H
# define EXEC_H

#include "../ast.h"
#include "../parser.h"
#include "../err.h"

#include <unistd.h>

int exec(struct ast_node *ast);

#endif /* EXEC_H */