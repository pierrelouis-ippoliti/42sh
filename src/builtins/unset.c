#include "builtins.h"

int unset_builtin(char **args)
{
    if (nb_arg(args) == 0)
        return (fprintf(stderr, "42sh: unset: not enough arguments\n"), 1);
    int i = 1;
    while (args[i])
    {
//        printf("getenv(OLDPWD): %s\n", getenv("OLDPWD"));
//        printf("unseting: %s\n", args[i]);
        if (unsetenv(args[i++]) == -1)
            return (perror("unset"), 1);
//        printf("getenv(OLDPWD): %s\n", getenv("OLDPWD"));
    }
    return (0);
}
