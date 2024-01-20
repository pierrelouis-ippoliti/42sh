#include "expand.h"

#include "../err/err.h"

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
