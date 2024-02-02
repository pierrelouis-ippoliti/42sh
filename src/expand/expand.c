#include "expand.h"

struct ast_node *expand(struct ast_node *ast)
{
    if (ast->value)
    {
        char *value_bis = ast->value;
        size_t incr = 0;

        while (incr < strlen(value_bis) && *(value_bis + incr) != '\0')
        {
            if ((incr > 0) && (*(value_bis + incr - 1) == '\''))
                incr--;
            if (*(value_bis + incr) == '\'')
            {
                if ((incr > 0) && (*(value_bis + incr - 1) == '\\'))
                    apply_single_quote(&value_bis, incr);
                else
                {
                    incr = expand_single_quotes(&value_bis, incr);
                    if (incr < (strlen(value_bis) - 1) && (*(value_bis + incr) == '\'' || *(value_bis + incr) == '"'))
                        incr--;
                    hlog("VALUE BIS: %s, %d", ERR_WARN, value_bis, incr);
                }
            }
            else if (*(value_bis + incr) == '"')
            {
                if ((incr > 0) && (*(value_bis + incr - 1) == '\\'))
                    apply_double_quote(&value_bis, incr);
                else
                {
                    incr = expand_double_quotes(&value_bis, incr);
                    if (incr < (strlen(value_bis) - 1) && (*(value_bis + incr) == '"' || *(value_bis + incr) == '\''))
                        incr--;
                    hlog("VALUE BIS: %s, %d", ERR_WARN, value_bis, incr);
                }
            }
            else if (*(value_bis + incr) == '$')
            {
                if (*(value_bis + incr + 1) == '{')
                    incr = expand_dollar_acc(&value_bis, incr);
                else
                    incr = expand_dollar(&value_bis, incr);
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
