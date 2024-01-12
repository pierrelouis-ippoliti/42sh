#include <string.h>
#include <stddef.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>

int valid_option(char c)
{
    return (c == 'n' || c == 'E' || c == 'e');
}

size_t     check_options(char **args, int *have_endline, int *interpretation)
{
    size_t  i;
    size_t  j;

    i = 1;
    *have_endline = 1;
    *interpretation = 1;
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
            i++;
    }
    return (i);
}

int print_interpreted(const char *str)
{
    for (size_t i = 0; i < strlen(str);i++)
    {
        if (str[i] == '\\' && i + 1 < strlen(str))
        {
            i++;
            switch (str[i])
            {
            case 'n':
                dprintf(1, "\n");
                break;
            
            case 't':
                dprintf(1, "\t");
                break;

            case '\\':
                dprintf(1, "\\");
                break;

            case 'r':
                dprintf(1, "\r");
                break;

            case 'v':
                dprintf(1, "\v");
                break;

            default:
                dprintf(1, "\\%c", str[i]);
                break;
            }
        }
        else
            dprintf(1, "%c", str[i]);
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
            dprintf(1, "%s", args[i]);
        if (args[i + 1])
            dprintf(1, " ");
        i++;
    }
}

int     echo(char **args)
{
        size_t  j;
        int have_endline;
        int interpretation;

        if (!args || !args[0] || strcmp(args[0], "echo") != 0)
                return (1);
        if (write(1, "", 0) == -1)
                return (perror("minishell: cd"), 1);
        j = check_options(args, &have_endline, &interpretation);
        _echo(args + j, interpretation);
        if (have_endline)
                dprintf(1, "\n");
        return (0);
}
