#include "builtins.h"

int nb_arg(char **args)
{
    int i;

    i = 0;
    while (args[i])
        i++;
    return (i - 1);
}

int valid_char(char c)
{
    int i = 0;
    static char *wrongs = "?*@$!%_.%#{}+";

    while (wrongs[i])
        if (c == wrongs[i++])
            return (0);
    return (1);
}

int write_ret_export_error(char *var)
{
    fprintf(stderr, "42sh: export: '%s': not a valid identifier\n", var);
    return (0);
}

int is_valid_id(char *var)
{
    int i = 0;
    while (var[i])
        if (!valid_char(var[i++]))
            return (write_ret_export_error(var));
    return (1);
}
