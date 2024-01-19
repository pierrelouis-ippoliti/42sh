#include <string.h>

#include "expand.h"
#include "../ast/ast.h"

void expand_single_quotes(char **value)
{
    char *value_bis = *value;
    size_t incr = 0;
    size_t length = strlen(value_bis);
    while ((*value)[incr] != '\0' && (*value)[incr] != '\'')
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
    if (*(value_bis + incr) == '\'')
    {
        *(value_bis + incr) = *(value_bis + incr + 1);
        incr++;
        length--;
        *(value_bis + length) = '\0';
        incr--;
    }
    *value = value_bis;
}
