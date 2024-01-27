#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include "builtins.h"

int unset_builtin(char **args)
{
    if (nb_arg(args) == 1)
        return (fprintf(stderr, "42sh: unset: not enough arguments\n"), 1);
    int i = 1;
    while (args[i])
        if (unsetenv(args[i++]) == -1)
            return (perror("unset"), 1);
    return (0);
}
