#include "expand.h"

#include <stdlib.h>
#include <string.h>

#include "../err/err.h"
#include "../main/shell.h"

struct ast_node *expand(struct ast_node *ast)
{
    if (ast->value)
    {
        char *value_bis = ast->value;
        size_t incr = 0;

        while (*(value_bis + incr) != '\0')
        {
            if (*(value_bis + incr) == '\'')
            {
                if ((incr > 0) && (*(value_bis + incr - 1) == '\\'))
                    apply_single_quote(&value_bis, incr);
                else
                    incr = expand_single_quotes(&value_bis, incr);
            }
            else if (*(value_bis + incr) == '"')
            {
                if ((incr > 0) && (*(value_bis + incr - 1) == '\\'))
                    apply_double_quote(&value_bis, incr);
                else
                    incr = expand_double_quotes(&value_bis, incr);
            }
            else if (*(value_bis + incr) == '$')
            {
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
                                //free(value_bis);
                                value_bis = new_value;
                                break;
                            }
                            val = val->next;
                        }
                        free(var_name);
                    }
                }
                else
                {
                    char *var_name_start = value_bis + incr + 1;
                    char *var_name_end = var_name_start;
                    while (isalnum(*var_name_end) || *var_name_end == '_')
                    {
                        var_name_end++;
                    }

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
                                malloc(strlen(value_bis) - strlen(var_name) - 1
                                       + strlen(val->value) + 1);
                            strncpy(new_value, value_bis, incr);
                            strcpy(new_value + incr, val->value);
                            strcpy(new_value + incr + strlen(val->value),
                                   value_bis + incr + strlen(var_name) + 1);
                            //free(value_bis);
                            value_bis = new_value;
                            break;
                        }
                        val = val->next;
                    }

                    free(var_name);
                }
            }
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
