#define _POSIX_C_SOURCE 200809L
#include <string.h>

#include "../err/err.h"
#include "../parser/parser.h"
#include "expand.h"

static void inside_exp_two(char **var_name_end)
{
    while (isalnum(**var_name_end) || **var_name_end == '_')
    {
        (*var_name_end)++;
    }
}

static void inside_exp_three(char **value_bis, size_t *incr, char *special_var,
                             char *var_name)
{
    char *new_value = hmalloc(strlen(*value_bis) - strlen(var_name) - 1
                              + strlen(special_var) + 1);
    strncpy(new_value, *value_bis, *incr);
    strcpy(new_value + *incr, special_var);
    strcpy(new_value + *incr + strlen(special_var),
           *value_bis + *incr + strlen(var_name) + 1);
    *value_bis = new_value;
    *incr += strlen(special_var) - strlen(var_name) - 1;
}

size_t expand_dollar(char **value_bis, size_t incr)
{
    char *var_name_start = *value_bis + incr + 1;
    if (!isalnum(*var_name_start) && *var_name_start != '_'
        && *var_name_start != '\'' && *var_name_start != '\"')
    {
        return incr;
    }

    char *var_name_end = var_name_start;
    inside_exp_two(&var_name_end);

    size_t var_name_len = var_name_end - var_name_start;
    char *var_name = malloc(var_name_len + 1);
    strncpy(var_name, var_name_start, var_name_len);
    var_name[var_name_len] = '\0';

    char *special_var = special_variable(var_name);

    if (special_var != NULL)
        inside_exp_three(value_bis, &incr, special_var, var_name);
    else
    {
        struct assignment *val = g_42sh->assignment;
        while (val != NULL)
        {
            if (val->name != NULL && var_name != NULL
                && !strcmp(val->name, var_name))
            {
                char *new_value = hmalloc(strlen(*value_bis) - strlen(var_name)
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
        if (val == NULL)
        {
            char *new_value =
                hmalloc(strlen(*value_bis) - strlen(var_name) - 1 + 1);
            strncpy(new_value, *value_bis, incr);
            strcpy(new_value + incr, *value_bis + incr + strlen(var_name) + 1);
            *value_bis = new_value;
        }
    }

    hfree(var_name);
    return incr;
}

char *exclamation(void)
{
    char *special_var = hmalloc(20);
    sprintf(special_var, "%d", g_42sh->last_exit_status);
    return special_var;
}

char *special_variable(char *var_name)
{
    if (strcmp(var_name, "@") == 0)
        return NULL;
    else if (strcmp(var_name, "*") == 0)
        return NULL;
    else if (strcmp(var_name, "?") == 0)
        exclamation();
    else if (strcmp(var_name, "$") == 0)
    {
        char *special_var = hmalloc(20);
        sprintf(special_var, "%d", getpid());
        return special_var;
    }
    else if (isdigit(var_name[0]))
    {
        int val = atoi(var_name);
        if (val >= 1 && val <= g_42sh->arg_count)
        {
            return strdup(g_42sh->arg[val - 1]);
        }
    }
    else if (strcmp(var_name, "#") == 0)
    {
        char *special_var = hmalloc(20);
        sprintf(special_var, "%d", g_42sh->arg_count);
        return special_var;
    }
    else if (strcmp(var_name, "RANDOM") == 0)
    {
        char *special_var = hmalloc(20);
        sprintf(special_var, "%d", rand() % 32768);
        return special_var;
    }
    else if (strcmp(var_name, "UID") == 0)
    {
        char *special_var = hmalloc(20);
        uid_t uid = getuid();
        sprintf(special_var, "%d", uid);
        return special_var;
    }
    else if (strcmp(var_name, "OLDPWD") == 0)
    {
        return getenv("OLDPWD");
    }
    else if (strcmp(var_name, "PWD") == 0)
    {
        return getenv("PWD");
    }
    else if (strcmp(var_name, "IFS") == 0)
    {
        return strdup(g_42sh->ifs);
    }
    return NULL;
}
