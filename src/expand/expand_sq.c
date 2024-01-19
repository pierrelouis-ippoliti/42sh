#include <string.h>

#include "expand.h"
#include "../ast/ast.h"

void clean_single_quotes(char **value)
{
    char *value_bis = *value;
    size_t incr = 0;
    size_t length = strlen(value_bis);
    while (incr != length)
    {
        if (*(value_bis + incr) == '\'')
        {
            size_t incr_bis = incr;
            while (incr_bis != (length - 1))
            {
                *(value_bis + incr_bis) = *(value_bis + incr_bis + 1);
                incr_bis++;
            }
            length--;
            *(value_bis + length) = '\0';
            incr--;
        }
        incr++;
    }
    if (*(value_bis + length) == '\'')
        *(value_bis + length) = '\0';
    *value = value_bis;
}

void expand_single_quotes(struct ast_node **ast)
{
    if (*(ast->type) != NODE_WORD)
        return;

    size_t incr = 0;
    while (incr != *(ast->children_count))
    {
        clean_single_quotes(*(ast->value));
        expand_single_quotes(*(ast->children[incr]));
        incr++;
    }
}
