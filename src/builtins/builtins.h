#ifndef BUILTINS_H
#define BUILTINS_H

#define _POSIX_C_SOURCE 200809L

int echo(char **args);
int exit_builtin(char **args);
int cd(char **args);
void print_cwd();

#endif /* BUILTINS_H */
