#include "exec.h"

int exec_simple_command(struct ast_node *ast)
{
    pretty_print(ast);
    if (is_builtin(ast->children[0]->value))
        return (exec_builtin(ast));
    else
        return (exec_extern_command(ast));
}