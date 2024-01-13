#include <stdio.h>
#include <string.h>

#include "../err/err.h"
#include "../exec/exec.h"
#include "../hmap/hmap.h"
#include "../io_backend/io_backend.h"
#include "../parser/parser.h"
#include "../pretty_printer/pretty_printer.h"

hshell *g_42sh = NULL;

int init_shell()
{
    g_42sh = malloc(sizeof(hshell));
    if (!g_42sh)
        return 0;
    return 1;
}

void free_shell()
{
    ast_free(g_42sh->ast);
    lexer_free(g_42sh->lexer);
    io_free(g_42sh->io);
    free(g_42sh);
}

int main(int argc, char **argv)
{
    if (!init_shell())
        return (hlog("Failed allocation of struct shell", ERR_ERROR, NULL), 1);
    struct io_backend *io = NULL;
    if (argc >= 3 && strcmp(argv[1], "-c") == 0)
    {
        io = io_create(INPUT_STRING, argv[2]);
    }
    else if (argc == 2)
        io = io_create(INPUT_FILE, argv[1]);
    else
        io = io_create(INPUT_STDIN, NULL);

    hlog("Reading input from %s", ERR_LOG, INPUT_SOURCES[io->source]);
    lexer_init(io);
    parse(g_42sh->lexer);
    int status = exec(g_42sh->ast);
    // pretty_print(ast);
    free_shell();
    return status;
}
