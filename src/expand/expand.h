#ifndef EXPAND_H
#define EXPAND_H

#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "../ast/ast.h"
#include "../err/err.h"
#include "../main/shell.h"

struct ast_node *expand(struct ast_node **ast);
size_t expand_single_quotes(char **value, size_t incr, size_t *sq_counter);
void apply_single_quote(char **value, size_t incr);
size_t expand_double_quotes(char **value, size_t incr, size_t *dq_counter);
void apply_double_quote(char **value, size_t incr);
size_t expand_dollar(char **value_bis, size_t incr);
size_t expand_dollar_acc(char **value_bis, size_t incr);
char *special_variable(char *var_name);

#endif /* EXPAND_H */
