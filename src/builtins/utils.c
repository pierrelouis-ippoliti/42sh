#include "builtins.h"

int nb_arg(char **args)
{
    int i;

    i = 0;
    while (args[i])
        i++;
    return (i - 1);
}
