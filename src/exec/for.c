#include "exec.h"

int exec_for(struct ast_node *ast)
{
    if (ast->children[1]->type == NODE_IN)
    {
        struct ast_node *word_list = ast->children[2];
        for (size_t i = 0; i < word_list->children_count; i++)
        {
            // set_variable(ast->children[0]->value,
            //              word_list->children[i]->value);
            int status = exec(ast->children[3]);
            if (status != 0)
            {
                return status;
            }
        }
    }
    else
    {
        return exec(ast->children[1]);
    }

    return 0;
}
