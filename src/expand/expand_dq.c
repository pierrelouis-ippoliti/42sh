#include <string.h>

#include "../err/err.h"
#include "expand.h"

size_t expand_double_quotes(char **value, size_t incr, size_t *dq_counter)
{
    char *value_copy = *value;
    *dq_counter = 0;
    size_t length = strlen(value_copy);
    while ((*(value_copy + incr) != '\0') && (*dq_counter != 2))
    {
        if (*(value_copy + incr) == '"')
        {
            if ((incr > 0) && (*(value_copy + incr - 1) == '\\'))
            {
                // hlog("BEFORE: %s", ERR_LOG, value_copy);
                apply_double_quote(&value_copy, incr);
                // hlog("AFTER: %s with incr: %d", ERR_LOG, value_copy, incr);
            }
            else
            {
                (*dq_counter)++;
                size_t incr_bis = incr;
                // hlog("VALUE COPY FIRST: %s, %d, %d", ERR_ERROR, value_copy, incr_bis, length);
                while (incr_bis < (length - 1))
                {
                    *(value_copy + incr_bis) = *(value_copy + incr_bis + 1);
                    incr_bis++;
                }
                length--;
                *(value_copy + length) = '\0';
                // hlog("VALUE COPY SECOND: %s, %d, %d", ERR_ERROR, value_copy, incr_bis, length);
                incr--;
            }
        }
		else if (*(value_copy + incr) == '$')
		{
			incr = expand_dollar(&value_copy, incr);
            length = strlen(value_copy);
		}
        incr++;
    }
    *value = value_copy;
    return incr;
}

void apply_double_quote(char **value, size_t incr)
{
    char *value_copy = *value;
    incr--;
    while (*(value_copy + incr) != '\0')
    {
        *(value_copy + incr) = *(value_copy + incr + 1);
        incr++;
    }
    *value = value_copy;
}
