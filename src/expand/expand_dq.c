#include "expand.h"

void clean_double_quotes(char **value)
{
    
}

void expand_double_quotes(struct ast_node **ast)
{
    if (*(ast->type) != NODE_WORD)
        return;

    size_t incr = 0;
    while (incr != *(ast->children_count))
    {
        clean_double_quotes(*(ast->value));
        expand_double_quotes(*(ast->children[incr]));
        incr++;
    }
}
