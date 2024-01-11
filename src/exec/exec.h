#ifndef EXEC_H
# define EXEC_H

#include "../ast/ast.h"
#include "../parser/parser.h"
#include "../err/err.h"

#include <unistd.h>

int exec(struct ast_node *ast);

#endif /* EXEC_H */