#include "builtins.h"

int unset_builtin(char **args)
{
    int i = 1;
    while (args[i])
    {
        unsetenv(args[i++]);
    }
    return (0);
}
