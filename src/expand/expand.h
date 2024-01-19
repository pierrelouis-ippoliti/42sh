#ifndef EXPAND_H
#define EXPAND_H

#include "../ast/ast.h"

void expand(struct ast_node **ast);
void expand_single_quotes(char **value);
void expand_double_quotes(char **value);

#endif /* EXPAND_H */
