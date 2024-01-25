#ifndef BUILTINS_H
#define BUILTINS_H

int echo(char **args);
int exit_builtin(char **args);
int cd(char **args);
void print_cwd();

#endif /* BUILTINS_H */
