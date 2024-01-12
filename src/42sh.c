#include <stdio.h>
#include <string.h>

#include "err/err.h"
#include "exec/exec.h"
#include "io_backend/io_backend.h"
#include "parser/parser.h"
#include "pretty_printer/pretty_printer.h"

int main(int argc, char **argv)
{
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
    struct lexer *lexer = lexer_init(io);
    struct ast_node *ast = parse(lexer);
    int status = exec(ast);
    // pretty_print(ast);
    ast_free(ast);
    lexer_free(lexer);
    io_free(io);
    return status;
}
