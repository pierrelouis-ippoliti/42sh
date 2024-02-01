#include <string.h>

#include "../err/err.h"
#include "expand.h"

size_t expand_dollar_acc(char **value_bis, size_t incr)
{
    char *var_name_start = *value_bis + incr + 2;
    if (!isalnum(*var_name_start) && *var_name_start != '_'
        && *var_name_start != '\'' && *var_name_start != '\"')
    {
        return incr;
    }
    char *var_name_end = strchr(var_name_start, '}');
    if (var_name_end != NULL)
    {
        size_t var_name_len = var_name_end - var_name_start;
        char *var_name = hmalloc(var_name_len + 1);
        strncpy(var_name, var_name_start, var_name_len);
        var_name[var_name_len] = '\0';

        struct assignment *val = g_42sh->assignment;
        while (val != NULL)
        {
            if (strcmp(val->name, var_name) == 0)
            {
                char *new_value = hmalloc(strlen(*value_bis) - strlen(var_name)
                                          - 3 + strlen(val->value) + 1);
                strncpy(new_value, *value_bis, incr);
                strcpy(new_value + incr, val->value);
                strcpy(new_value + incr + strlen(val->value),
                       *value_bis + incr + strlen(var_name) + 3);
                *value_bis = new_value;
                incr += strlen(val->value) - strlen(var_name) - 3;
                break;
            }
            val = val->next;
        }
        hfree(var_name);
    }
    return incr;
}
