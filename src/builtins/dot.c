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
#include "builtins.h"

int _dot(char *file)
{
    char *file_copy = strdup(file);
    //    free_shell();
    //    init_shell();
    io_create(INPUT_FILE, file_copy);
    free(file_copy);
    lexer_init(g_42sh->io);
    g_42sh->ast = parse(g_42sh->lexer);
    if (!g_42sh->ast)
        return (1);
    g_42sh->ast = expand(g_42sh->ast);
    int status = exec(g_42sh->ast);
    free_shell();
    _exit(status);
}

int dot(char **args)
{
    if (nb_arg(args) != 1)
        return (fprintf(stderr, "42sh: dot: wrong argument number\n"));

    int pid = fork();
    if (pid == -1)
        return (1);
    else if (pid == 0)
        _dot(args[1]);
    int status;
    waitpid(pid, &status, 0);
    int code = WEXITSTATUS(status);
    return (code);
}
