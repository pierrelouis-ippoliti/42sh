#include "exec.h"

int exec_negation(struct ast_node *ast)
{
    int ret = exec_pipeline(ast->children[0]);
    return (ret == 0);
}
