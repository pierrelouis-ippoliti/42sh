#ifndef QUARANTEDEUXSH_H
#define QUARANTEDEUXSH_H

#include "../err/err.h"
#include "../exec/exec.h"
#include "../hmap/hmap.h"
#include "../io_backend/io_backend.h"
#include "../parser/parser.h"
#include "../pretty_printer/pretty_printer.h"

typedef struct shell
{
    struct hmap *hmap;
} hshell;

extern hshell *g_42sh;

#endif /* QUARANTEDEUXSH_H */
