#define _POSIX_C_SOURCE 200809L

#include "exec.h"

int exec(struct ast_node *ast)
{
    if (ast == NULL)
        return (hlog("AST is NULL\n", 2, NULL), 2);
    if (ast->type == NODE_SIMPLE_COMMAND)
        return (exec_simple_command(ast));
    else if (ast->type == NODE_COMPOUND_LIST)
        return (exec_compound_list(ast));
    else if (ast->type == NODE_LIST)
        return (exec_list(ast));
    else if (ast->type == NODE_PIPELINE)
        return (exec_pipeline(ast));
    else if (ast->type == NODE_RULE_IF)
        return (exec_if(ast));
    else if (ast->type == NODE_NEGATION)
        return (exec_negation(ast));
    else if (ast->type == NODE_ROOT)
        return (exec(ast->children[0]));
    else if (ast->type == NODE_RULE_WHILE)
        return (exec_while(ast));
    else if (ast->type == NODE_RULE_UNTIL)
        return (exec_until(ast));
    else if (ast->type == NODE_RULE_FOR)
        return (exec_for(ast));
    else if (ast->type == NODE_AND_OR)
        return (exec_and_or(ast));
    else if (ast->type == NODE_INPUT)
        return 0;
    else if (ast->type == NODE_COMMAND)
        return 0;
    else
        hlog("Cant handle other node type for the moment: %d\n", 2, ast->type);
    return (2);
}
