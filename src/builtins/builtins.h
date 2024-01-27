#ifndef BUILTINS_H
#define BUILTINS_H

#define _POSIX_C_SOURCE 200809L

int echo(char **args);
int exit_builtin(char **args);
int cd(char **args);
int export_builtin(char **args);
int unset_builtin(char **args);
int dot(char **args);
int	nb_arg(char **args);

#endif /* BUILTINS_H */
