#include "builtins.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <string.h>

void get_cwd()
{
    char buffer[4096]; // Assuming a reasonable buffer size

    if (getcwd(buffer, sizeof(buffer)) != NULL) {
        printf("Current working directory: %s\n", buffer);
    } else {
        perror("getcwd() error");
    }
}

int change_dir(const char *dest)
{
    int ret;
    if (strcmp(dest, "-") == 0)
        ret = chdir(getenv("OLDPWD")); 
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
        ret = setenv("OLDPWD", getenv("PWD"), 1);
        ret = setenv("PWD", buffer, 1);
    }
    return (ret);
}

int len_arg(char **args)
{
    int i = 0;

    if (!args)
        return (0);
    while (args[i])
        i++;
    return (i);
}

int cd(char **args)
{
    int len = len_arg(args);

    if (len == 1)
    {
        const char *home = getenv("HOME");
        if (home)
            return (change_dir(home));
        else
            return (1);
    }
    else if (len == 2)
    {
        change_dir(args[1]);
    }
    else
    {
        return (fprintf(stderr, "cd: too many arguments"), 1);
    }

    return (0);
}