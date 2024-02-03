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
    g_42sh->vector = vector_init(VECTOR_DEFAULT_SIZE);
    g_42sh->ionumber = 0;
    g_42sh->assignment = NULL;
    g_42sh->arg = NULL;
    g_42sh->arg_count = 0;
    g_42sh->pwd = NULL;
    g_42sh->ifs = strdup(" \t\n");
    struct ast_node *func_ast = ast_create(NODE_ROOT, NULL);
    g_42sh->func_ast = func_ast;
    g_42sh->prettyprinter = 0;
    return 1;
}

void free_shell(void)
{
    struct assignment *current = g_42sh->assignment;
    while (current != NULL)
    {
        struct assignment *next = current->next;
        hfree(current->name);
        hfree(current->value);
        // free(current);
        current = next;
    }
    g_42sh->assignment = NULL;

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

    lexer_init(g_42sh->io);
    struct token token = lexer_peek(g_42sh->lexer);
    int status = 0;

    while (token.type != TOKEN_EOI)
    {
        g_42sh->ast = parse(g_42sh->lexer);
        if (!(g_42sh->ast))
        {
            hlog("AST NULL", ERR_ERROR, NULL);
            return 2;
        }
        g_42sh->ast = expand(&g_42sh->ast);
        g_42sh->func_ast = expand(&g_42sh->func_ast);
        if (!(g_42sh->ast))
            return 2;
        if (g_42sh->prettyprinter)
        {
            pretty_print(g_42sh->ast);
            pretty_print(g_42sh->func_ast);
        }
        status = exec(g_42sh->ast);
        token = lexer_pop(g_42sh->lexer);
        token = lexer_peek(g_42sh->lexer);
    }
    free_shell();
    return status;
}
