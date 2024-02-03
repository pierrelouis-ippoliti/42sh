#include "builtins.h"

int set_empty(char *arg)
{
    if (!is_valid_id(arg))
        return (1);
    if (setenv(arg, "", 0) == -1)
        return (1);
    return (0);
}

int set_var_env(char *arg)
{
    int ret;
    char *var = arg;
    char *val = strchr(arg, '=');

    val[0] = 0;
    val++;

    if (!is_valid_id(var))
    {
        ret = write_ret_export_error(var);
        val--;
        val[0] = '=';
        return (ret);
    }
    else
    {
        ret = setenv(var, val, 1);
        if (ret == -1)
            return (1);
    }
    return (0);
}

int set_env(char *arg)
{
    if (strchr(arg, '=') == NULL)
        return (set_empty(arg));
    return (set_var_env(arg));
}

int export_builtin(char **args)
{
    if (nb_arg(args) != 1)
        return (fprintf(stderr, "42sh: export: wronge number of args\n"), 1);
    return (set_env(args[1]));
}
