#ifndef EXPAND_H
#define EXPAND_H

#include "../ast/ast.h"

struct ast_node *expand(struct ast_node *ast);
size_t expand_single_quotes(char **value, size_t incr);
void apply_single_quote(char **value, size_t incr);
size_t expand_double_quotes(char **value, size_t incr);
void apply_double_quote(char **value, size_t incr);

#endif /* EXPAND_H */
