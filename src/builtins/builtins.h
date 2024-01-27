#ifndef BUILTINS_H
#define BUILTINS_H

#define _POSIX_C_SOURCE 200809L

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../ast/ast.h"
#include "../err/err.h"
#include "../exec/exec.h"
#include "../expand/expand.h"
#include "../hmap/hmap.h"
#include "../io_backend/io_backend.h"
#include "../main/shell.h"
#include "../parser/parser.h"
#include "../pretty_printer/pretty_printer.h"
#include "../vector/vector.h"

int echo(char **args);
int exit_builtin(char **args);
int cd(char **args);
int export_builtin(char **args);
int unset_builtin(char **args);
int dot(char **args);
int	nb_arg(char **args);

#endif /* BUILTINS_H */
