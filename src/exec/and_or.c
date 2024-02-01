#include "exec.h"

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
            if (operation_type == 0)
                last_return_code = exec(ast->children[incr]);
            else if (operation_type == 2 && last_return_code > 0)
                last_return_code = exec(ast->children[incr]);
            else if (operation_type == 1 && !last_return_code)
                last_return_code = exec(ast->children[incr]);
        }
        incr++;
    }
    return last_return_code;
}
