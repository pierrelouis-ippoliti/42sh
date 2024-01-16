#include "exec.h"

int exec_simple_command(struct ast_node *ast)
{
//    hlog("Executing simple command", 0, NULL);
    if (is_builtin(ast->children[0]->value))
        return (exec_builtin(ast));
    else
        return (exec_extern_command(ast));
}