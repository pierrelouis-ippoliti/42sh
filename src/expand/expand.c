#include "expand.h"

#include <stdlib.h>
#include <string.h>

#include "../err/err.h"
#include "../main/shell.h"

struct ast_node *expand(struct ast_node *ast)
{
	if (ast->value)
    {
        hlog("%s", ERR_LOG, ast->value);
        char *value_bis = ast->value;
        size_t incr = 0;

        while (*(value_bis + incr) != '\0')
        {
            if (*(value_bis + incr) == '\'')
            {
                // hlog("Value before single quote expansion: %s", ERR_LOG,
                // value_bis);
                if ((incr > 0) && (*(value_bis + incr - 1) == '\\'))
                    apply_single_quote(&value_bis, incr);
                else
                    incr = expand_single_quotes(&value_bis, incr);
                // hlog("Value after single quote expansion: %s with incr: %d",
                // ERR_LOG, value_bis, incr);
            }
            else if (*(value_bis + incr) == '"')
            {
                // hlog("Value before double quote expansion: %s", ERR_LOG,
                // value_bis);
                if ((incr > 0) && (*(value_bis + incr - 1) == '\\'))
                    apply_double_quote(&value_bis, incr);
                else
                    incr = expand_double_quotes(&value_bis, incr);
                // hlog("Value after double quote expansion: %s", ERR_LOG,
                // value_bis);
            }
            /*else if (*(value_bis + incr) == '$')
            {
                hlog("on teste %s", ERR_LOG, value_bis);
                if (*(value_bis + incr + 1) == '{')
                {
                    char *var_name_start = value_bis + incr + 2;
                    char *var_name_end = strchr(var_name_start, '}');
                    if (var_name_end != NULL)
                    {
                        size_t var_name_len = var_name_end - var_name_start;
                        char *var_name = malloc(var_name_len + 1);
                        strncpy(var_name, var_name_start, var_name_len);
                        var_name[var_name_len] = '\0';

                        struct assignment *val = g_42sh->assignment;
                        while (val != NULL)
                        {
                            if (strcmp(val->name, var_name) == 0)
                            {
                                char *new_value =
                                    malloc(strlen(value_bis) - strlen(var_name)
                                           - 3 + strlen(val->value) + 1);
                                strncpy(new_value, value_bis, incr);
                                strcpy(new_value + incr, val->value);
                                strcpy(new_value + incr + strlen(val->value),
                                       value_bis + incr + strlen(var_name) + 3);
                                free(value_bis);
                                value_bis = new_value;
                                break;
                            }
                            val = val->next;
                        }
                        free(var_name);
                    }
                }
            }*/
            incr++;
        }
        ast->value = value_bis;
    }

    size_t incr = 0;
    while (incr != ast->children_count)
    {
        ast->children[incr] = expand(ast->children[incr]);
        incr++;
    }
    return ast;
}
