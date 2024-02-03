#include "builtins.h"

int change_dir(const char *dest)
{
    int ret;
    if (strcmp(dest, "-") == 0)
    {
        ret = chdir(getenv("OLDPWD"));
        printf("%s\n", getenv("OLDPWD"));
        fflush(stdout);
    }
    else if (strcmp(dest, "--") == 0)
    {
        return (0);
    }
    else
        ret = chdir(dest);
    if (ret == -1)
    {
        perror("chdir");
        return (1);
    }
    char buffer[4096];
    if (getcwd(buffer, sizeof(buffer)) != NULL)
    {
        if (getenv("PWD"))
            ret = setenv("OLDPWD", getenv("PWD"), 1);
        ret = setenv("PWD", buffer, 1);
    }
    return (ret);
}

int cd(char **args)
{
    int len = nb_arg(args);

    if (len == 0)
    {
        const char *home = getenv("HOME");
        if (home)
            return (change_dir(home));
        else
            return (1);
    }
    else if (len == 1)
    {
        return (change_dir(args[1]));
    }
    else
    {
        return (fprintf(stderr, "cd: too many arguments"), 1);
    }

    return (0);
}
