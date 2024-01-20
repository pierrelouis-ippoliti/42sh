#include "exec.h"

int exec_while(struct ast_node *ast)
{
    if (ast == NULL)
        return 2;
    while (exec(ast->children[1]) == 0)
    {
        int result = exec(ast->children[3]);
        if (result != 0)
            return result;
    }
    return 0;
}
