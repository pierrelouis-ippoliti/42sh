#include "exec.h"

int exec_if(struct ast_node *ast)
{
    if (exec(ast->children[1]) == 0)
    {
        return (exec(ast->children[3]));
    }
    size_t i;
    for (i = 4; i < ast->children_count && ast->children[i]->type == NODE_ELIF;
         i += 4)
    {
        if (exec(ast->children[i + 1]) == 0)
            return (exec(ast->children[i + 3]));
    }
    if (i < ast->children_count && ast->children[i]->type == NODE_ELSE)
    {
        return (exec(ast->children[i + 1]));
    }
    return (0);
}
