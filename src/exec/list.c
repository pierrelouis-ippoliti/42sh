#include "exec.h"

int exec_list(struct ast_node *ast)
{
    int ret = 1;
    for (size_t i = 0; i < ast->children_count; i++)
        ret = exec_pipeline(ast->children[i]);
    return (ret);
}
