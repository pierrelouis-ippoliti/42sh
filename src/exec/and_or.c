#include "exec.h"

int exec_and_or(struct ast_node *ast, int last_return_code)
{
    // type = 0 <=> AND &&
    // type = 1 <=> OR ||
    int ret = last_return_code;
    short type = (*(short *)(ast->value));

    if (type == 0 && last_return_code == 0 && ast->children[0])
        ret = exec(ast->children[0]);

    if (type == 1 && last_return_code != 0 && ast->children[0])
        ret = exec(ast->children[0]);

    if (ast->children_count == 2 && ast->children[1]->type == NODE_AND_OR)
        return exec_and_or(ast->children[1], ret);

    return ret;
}
