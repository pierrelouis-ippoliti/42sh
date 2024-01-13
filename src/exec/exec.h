#ifndef EXEC_H
#define EXEC_H

#include <unistd.h>

#include "../ast/ast.h"
#include "../err/err.h"
#include "../parser/parser.h"

int exec(struct ast_node *ast);

#endif /* EXEC_H */
