#include "exec.h"

int exec_list(struct ast_node *ast)
{
    int ret = 1;
    for (size_t i = 0; i < ast->children_count; i++)
    {
        if (ast->children[i] == 0)
            return ret;
        if (ast->children[i]->type == NODE_PIPELINE)
            ret = exec(ast->children[i]);
        else if (ast->children[i]->type == NODE_AND_OR)
            ret = exec_and_or(ast->children[i], ret);
    }
    return (ret);
}
