#include <string.h>

#include "../ast/ast.h"
#include "../err/err.h"
#include "expand.h"

size_t expand_single_quotes(char **value, size_t incr)
{
    hlog("PASS EXPAND SINGLE QUOTES", ERR_ERROR, NULL);
    char *value_copy = *value;
    size_t sq_counter = 0;
    size_t length = strlen(value_copy);
    while ((*(value_copy + incr) != '\0') && (sq_counter != 2))
    {
        if (*(value_copy + incr) == '\'')
        {
            sq_counter++;
            size_t incr_bis = incr;
            while (incr_bis != (length - 1))
            {
                *(value_copy + incr_bis) = *(value_copy + incr_bis + 1);
                incr_bis++;
            }
            length--;
            *(value_copy + length) = '\0';
            incr--;
        }
        incr++;
    }
    *value = value_copy;
    return incr;
}

void apply_single_quote(char **value, size_t incr)
{
    hlog("PASS APPLY SINGLE QUOTE", ERR_ERROR, NULL);
    char *value_copy = *value;
    incr--;
    while (*(value_copy + incr) != '\0')
    {
        *(value_copy + incr) = *(value_copy + incr + 1);
        incr++;
    }
    *value = value_copy;
}
