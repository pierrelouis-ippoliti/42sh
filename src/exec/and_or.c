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

// QUAND C'EST ZERO C'EST BON
int exec_and_or(struct ast_node *ast)
{
    if (ast->type != NODE_AND_OR)
        return 0;

    size_t incr = 0;
    int operation_type = 0;
    int last_return_code = 0;
    while (incr != ast->children_count)
    {
        if (ast->children[incr]->type == NODE_AND_IF)
            operation_type = 1;
        else if (ast->children[incr]->type == NODE_OR_IF)
            operation_type = 2;
        else
        {
            hlog("PASS HERE", ERR_ERROR, NULL);
            if (operation_type == 0)
                last_return_code = exec(ast->children[incr]);
            else if (operation_type == 1 && !last_return_code)
                last_return_code = exec(ast->children[incr]);
            else if (operation_type == 2 && last_return_code > 0)
                last_return_code = exec(ast->children[incr]);
            else if (operation_type == 2 && !last_return_code)
                return 0;
            else
                return 1;
        }
        hlog("LAST RETURN CODE: %d", ERR_ERROR, last_return_code);
        incr++;
    }
    return last_return_code;
}
