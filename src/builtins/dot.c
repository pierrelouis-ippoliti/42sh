#include "builtins.h"
#include <stdio.h>
#include <unistd.h>

int _dot(char *file)
{
    free_shell();
    io_create(INPUT_FILE, file);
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
        _dot(file);

    int status;
    waitpid(pid, &status, 0);
    int code = WEXITSTATUS(status);
    return (code);
}