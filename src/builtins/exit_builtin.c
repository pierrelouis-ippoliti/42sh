#include "builtins.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

int	is_numeric(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	if (c == '-')
		return (1);
	if (c == '+')
		return (1);
	return (0);
}

int	is_str_numeric(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		if (!is_numeric(str[i++]))
			return (0);
	return (1);
}

int	nb_arg(char **args)
{
	int	i;

	i = 0;
	while (args[i])
		i++;
	return (i - 1);
}

int	exit_builtin(char **args)
{
	printf("exit\n");
	if (nb_arg(args) == 0)
	{
		_exit(0);
	}
	else
	{
		if (is_str_numeric(args[1]))
		{
			if (nb_arg(args) > 1)
			{
				fprintf(stderr, "exit: too many arugments\n");
				return (1);
			}
			_exit(atoi(args[1]));
		}
		fprintf(stderr, "exit: numeric argument required\n");
		_exit(2);
	}
	return (0);
}