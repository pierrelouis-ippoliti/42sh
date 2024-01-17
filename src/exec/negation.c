#include "exec.h"

int negation(struct ast_node *ast)
{
    int ret = exec_pipeline(ast->children[0]);
    return (ret == 0);
}