#include <string.h>

#include "../err/err.h"
#include "expand.h"

size_t expand_dollar(char **value_bis, size_t incr)
{
    char *var_name_start = *value_bis + incr + 1;
    char *var_name_end = var_name_start;
    while (isalnum(*var_name_end) || *var_name_end == '_')
    {
        var_name_end++;
    }

    size_t var_name_len = var_name_end - var_name_start;
    char *var_name = malloc(var_name_len + 1);
    strncpy(var_name, var_name_start, var_name_len);
    var_name[var_name_len] = '\0';
	
    //char *special_var = special_variable(var_name);
    char *special_var = NULL;

	if (special_var != NULL)
    {
        char *new_value = malloc(strlen(*value_bis) - strlen(var_name) - 1
                                 + strlen(special_var) + 1);
        strncpy(new_value, *value_bis, incr);
        strcpy(new_value + incr, special_var);
        strcpy(new_value + incr + strlen(special_var),
               *value_bis + incr + strlen(var_name) + 1);
        *value_bis = new_value;
        incr += strlen(special_var) - strlen(var_name) - 1;
        free(special_var);
    }
    else
    {
        struct assignment *val = g_42sh->assignment;
        while (val != NULL)
        {
            if (strcmp(val->name, var_name) == 0)
            {
                char *new_value = malloc(strlen(*value_bis) - strlen(var_name)
                                         - 1 + strlen(val->value) + 1);
                strncpy(new_value, *value_bis, incr);
                strcpy(new_value + incr, val->value);
                strcpy(new_value + incr + strlen(val->value),
                       *value_bis + incr + strlen(var_name) + 1);
                *value_bis = new_value;
                incr += strlen(val->value) - strlen(var_name) - 1;
                break;
            }
            val = val->next;
        }
    }

    free(var_name);
    return incr;
}

/*static char *special_variable(char *var_name)
{
    if (strcmp(var_name, "@") == 0)
    {
        // Handle $@
    }
    else if (strcmp(var_name, "*") == 0)
    {
        // Handle $*
    }
    else if (strcmp(var_name, "?") == 0)
    {
        // Handle $?
    }
    else if (strcmp(var_name, "$") == 0)
    {
        // Handle $$
    }
    else if (isdigit(var_name[0]))
    {
        // Handle $1 … $n
    }
    else if (strcmp(var_name, "#") == 0)
    {
        // Handle $#
    }
    else if (strcmp(var_name, "RANDOM") == 0)
    {
        // Handle $RANDOM
    }
    else if (strcmp(var_name, "UID") == 0)
    {
        // Handle $UID
    }
    else if (strcmp(var_name, "OLDPWD") == 0)
    {
        // Handle $OLDPWD
    }
    else if (strcmp(var_name, "PWD") == 0)
    {
        // Handle $PWD
    }
    else if (strcmp(var_name, "IFS") == 0)
    {
        // Handle $IFS
    }
    return NULL;
}*/
