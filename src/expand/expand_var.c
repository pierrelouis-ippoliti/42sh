#include "../ast/ast.h"
#include "../err/err.h"
#include "expand.h"

void expand_variables(char **value, size_t incr)
{
    char *value_copy = *value;
    size_t is_sq_quoted = 0;
    size_t is_dq_quoted = 0;

    while (*(value_copy + incr) != '\0')
    {
        if (*(value_copy + incr) == '\'')
            is_sq_quoted = !is_sq_quoted;
        else if (*(value_copy + incr) == '"')
            is_dq_quoted = !is_dq_quoted;
        else if (*(value_copy + incr) == "$")
        {
            if ((is_dq_quoted && !is_sq_quoted) || (!is_dq_quoted && !is_sq_quoted))
            {
                if (*(value_copy + incr + 1) == '{')
                {
                    size_t incr_bis = incr;
                    while ((*(value_copy + incr_bis) != '\0') && (*(value_copy + incr_bis) != '}'))
                    {
                        if (*(value_copy + incr_bis) == ' ')
                        {
                            // HANDLE ICI UNE ERREUR
                        }
                        
                    }
                }
            }
        }
        incr++;
    }
    *value = value_copy;
    return incr;
}

int main(void)
{
    char *test = "echo $var";
    return 0;
}
