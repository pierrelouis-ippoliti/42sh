#include "exec.h"

int exec_list(struct ast_node *ast)
{
    hlog("PASS EXEC LIST", ERR_LOG, NULL);
    int ret = 1;
    for (size_t i = 0; i < ast->children_count; i++)
    {
        if (ast->children[i]->type == NODE_SIMPLE_COMMAND)
            hlog("IS A SIMPLE_COMMAND", ERR_LOG, NULL);
        if (ast->children[i] == 0)
            return ret;
        else if (ast->children[i]->type == NODE_SIMPLE_COMMAND)
            ret = exec_simple_command(ast->children[i]);
        if (ast->children[i]->type == NODE_PIPELINE)
            ret = exec(ast->children[i]);
        else if (ast->children[i]->type == NODE_AND_OR)
            ret = exec_and_or(ast->children[i]);
        else
            ret = exec(ast->children[i]);
    }
    return (ret);
}
