#include "exec.h"

/*int exec_and_or(struct ast_node *ast, int last_return_code)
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
}*/

int exec_and_or(struct ast_node *ast)
{
    hlog("PASS IN EXEC AND OR", ERR_ERROR, NULL);
    if (ast->type != NODE_AND_OR)
        return 0;

    size_t incr = 0;
    int operation_type = 0;
    int last_return_code = 0;
    while (incr != ast->children_count)
    {
        if (ast->children[incr]->type == NODE_AND_IF)
            operation_type = 1;
        else if (ast->children[incr]->type == NODE_AND_OR)
            operation_type = 2;
        else
        {
            if (operation_type == 0)
                last_return_code = exec(ast->children[incr]);
            else if (operation_type == 1 && !last_return_code)
                last_return_code = exec(ast->children[incr]);
            else if (operation_type == 2 && last_return_code > 0)
                last_return_code = exec(ast->children[incr]);
            else
                return 1;
        }
        incr++;
    }
    return last_return_code;
}
