#include "exec.h"

int exec_pipeline(struct ast_node *ast)
{
    hlog("Exec pipeline", 0, NULL);
    pretty_print(ast);
    return (exec(ast->children[0]));
}
