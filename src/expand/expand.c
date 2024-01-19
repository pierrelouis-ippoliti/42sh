#include "expand.h"

void expand(struct ast_node **ast)
{
    if (*(ast->type != NODE_WORD))
        return;

    size_t incr = 0;

    while ((*ast)->value[incr] != '\0')
    {
        if ((*ast)->value[incr] == '\'')
        {
            hlog("Value before single quote expansion: %s", ERR_LOG, (*ast)->value);
            expand_single_quotes(&((*ast)->value));
            hlog("Value after single quote expansion: %s", ERR_LOG, (*ast)->value);
        }
        else if ((*ast)->value[incr] == '"')
        {
            hlog("Value before double quote expansion: %s", ERR_LOG, (*ast)->value);
            expand_double_quotes(&((*ast)->value));
            hlog("Value after double quote expansion: %s", ERR_LOG, (*ast)->value);
        }
        incr++;
    }


    while (incr != (*ast)->children_count)
    {
        size_t incr_bis = 0;
        expand((*ast->children[incr]));
        incr++;
    }
}
