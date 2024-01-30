#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "builtins.h"

int valid_option(char c)
{
    return (c == 'n' || c == 'E' || c == 'e');
}

size_t check_options(char **args, int *have_endline, int *interpretation)
{
    size_t i;
    size_t j;

    i = 1;
    *have_endline = 1;
    *interpretation = 0;
    while (args && args[i] && args[i][0] == '-')
    {
        j = 1;
        while (valid_option(args[i][j]))
        {
            if (args[i][j] == 'n')
                *have_endline = 0;
            else if (args[i][j] == 'E')
                *interpretation = 0;
            else if (args[i][j] == 'e')
                *interpretation = 1;
            j++;
        }
        if (args[i][j] != 0)
            return (*have_endline = 1, *interpretation = 1, i);
        i++;
    }
    return (i);
}

void print_interpreted(const char *str)
{
    if (!str)
        return;
    size_t size = strlen(str);
    for (size_t i = 0; i < size; i++)
    {
        if (str[i] == '\\' && i + 1 < size)
        {
            i++;
            switch (str[i])
            {
            case 'n':
                printf("\n");
                break;

            case 't':
                printf("\t");
                break;

            case '\\':
                printf("\\");
                break;

            case 'r':
                printf("\r");
                break;

            case 'v':
                printf("\v");
                break;

            default:
                printf("\\%c", str[i]);
                break;
            }
        }
        else
            printf("%c", str[i]);
    }
}
int _echo(char **args, int interpretation)
{
    int i = 0;
    while (args[i])
    {
        if (interpretation)
            print_interpreted(args[i]);
        else
            printf("%s", args[i]);
        if (args[i + 1])
            printf(" ");
        i++;
    }
    return (0);
}

int echo(char **args)
{
    size_t j;
    int have_endline;
    int interpretation;

    if (!args || !args[0] || strcmp(args[0], "echo") != 0)
        return (1);
    if (write(1, "", 0) == -1)
        return (perror("minishell: cd"), 1);
    j = check_options(args, &have_endline, &interpretation);
    _echo(args + j, interpretation);
    if (have_endline)
        printf("\n");
    fflush(stdout);
    return (0);
}
