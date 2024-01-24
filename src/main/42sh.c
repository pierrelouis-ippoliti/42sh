#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>

#include "../ast/ast.h"
#include "../err/err.h"
#include "../exec/exec.h"
#include "../expand/expand.h"
#include "../hmap/hmap.h"
#include "../io_backend/io_backend.h"
#include "../parser/parser.h"
#include "../pretty_printer/pretty_printer.h"
#include "../vector/vector.h"

struct shell *g_42sh = NULL;

int init_shell(void)
{
    g_42sh = malloc(sizeof(struct shell));
    if (!g_42sh)
        return 0;
    g_42sh->hmap = hmap_init();
    // g_42sh->buffer = hcalloc(4096, sizeof(char));
    // g_42sh->buffer_length = 0;
    g_42sh->vector = vector_init(4096);
    g_42sh->ionumber = 0;

	g_42sh->arg = NULL;
    g_42sh->arg_count = 0;
	g_42sh->pwd = NULL;
	g_42sh->ifs = strdup(" \t\n");
    return 1;
}

void free_shell(void)
{
    ast_destroy(&g_42sh->ast);
    lexer_free(g_42sh->lexer);
    vector_destroy(g_42sh->vector);
    io_free(g_42sh->io);
    hmap_destroy();
	
	free(g_42sh->pwd);
    free(g_42sh->ifs);

    free(g_42sh);
}

int main(int argc, char **argv)
{
    if (!init_shell())
        return (hlog("Failed allocation of struct shell", ERR_ERROR, NULL), 1);
    g_42sh->prettyprinter = 0;

	g_42sh->arg = argv + 1;
    g_42sh->arg_count = argc - 1;

    if (argc == 4 && strcmp(argv[1], "-c") == 0)
    {
        if (strcmp(argv[3], "--prettyprint") == 0)
            g_42sh->prettyprinter = 1;
        io_create(INPUT_STRING, argv[2]);
    }
    else if (argc == 3 && strcmp(argv[1], "-c") == 0)
    {
        io_create(INPUT_STRING, argv[2]);
    }
    else if (argc == 3)
    {
        if (strcmp(argv[1], "--prettyprint") == 0)
        {
            g_42sh->prettyprinter = 1;
            io_create(INPUT_FILE, argv[2]);
        }
    }
    else if (argc == 2)
    {
        if (strcmp(argv[1], "--prettyprint") == 0)
        {
            g_42sh->prettyprinter = 1;
            io_create(INPUT_STDIN, NULL);
        }
        else
            io_create(INPUT_FILE, argv[1]);
    }
    else
        io_create(INPUT_STDIN, NULL);
    hlog("Reading input from %s", ERR_LOG, INPUT_SOURCES[g_42sh->io->source]);
    lexer_init(g_42sh->io);
    g_42sh->ast = parse(g_42sh->lexer);
    if (!(g_42sh->ast))
    {
        hlog("AST NULL", ERR_ERROR, NULL);
        return 1;
    }
    hlog("Parsing finished", ERR_LOG, NULL);
    g_42sh->ast = expand(g_42sh->ast);
    hlog("Expanding finished", ERR_LOG, NULL);
    if (g_42sh->prettyprinter)
        pretty_print(g_42sh->ast);
    int status = exec(g_42sh->ast);
    free_shell();
    return status;
}
