#include "expand.h"

static int is_valid_var_name(const char *name)
{
    if (!isalpha((unsigned char)*name) && *name != '_')
        return 0;

    while (*++name)
    {
        if (!isalnum((unsigned char)*name) && *name != '_')
            return 0;
    }

    return 1;
}

static struct ast_node *expand_exit(struct ast_node **ast, int exit_code)
{
    if (!exit_code)
        return *ast;
    else
    {
        hlog("Unexpected EOI while looking for a quote", ERR_ERROR, NULL);
        ast_destroy(&(g_42sh->ast));
        return NULL;
    }
}

static int __assign(char **_value_bis)
{
    char *value_bis = *_value_bis;
    char *name = strtok(value_bis, "=");
    char *value = strtok(NULL, "=");
    if (value && is_valid_var_name(name))
    {
        name = hstrdup(name);
        value = hstrdup(value);

        struct assignment *new_assignment = hmalloc(sizeof(struct assignment));

        new_assignment->name = name;
        new_assignment->value = value;
        new_assignment->next = g_42sh->assignment;
        g_42sh->assignment = new_assignment;
        *_value_bis = value_bis;
        return 1;
    }
    *_value_bis = value_bis;
    return 0;
}

static int __while(size_t *_incr, char **_value_bis, size_t *counter)
{
    size_t incr = *_incr;
    char *value_bis = *_value_bis;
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
                incr = expand_single_quotes(&value_bis, incr, counter);
                incr--;
            }
        }
        else if (*(value_bis + incr) == '"')
        {
            if ((incr > 0) && (*(value_bis + incr - 1) == '\\'))
                apply_double_quote(&value_bis, incr);
            else
            {
                incr = expand_double_quotes(&value_bis, incr, counter);
                if (incr < (strlen(value_bis) - 1)
                    && (*(value_bis + incr) == '"'
                        || *(value_bis + incr) == '\''))
                    incr--;
                if (*(value_bis + incr) == '"')
                    incr--;
            }
        }
        else if (*(value_bis + incr) == '=')
        {
            if (__assign(&value_bis))
                break;
        }
        else if (*(value_bis + incr) == '$')
        {
            if (*(value_bis + incr + 1) == '{')
                incr = expand_dollar_acc(&value_bis, incr);
            else
                incr = expand_dollar(&value_bis, incr);
            incr--;
        }

        if (*counter != 0 && *counter != 2)
            return 1;

        incr++;
    }
    *_incr = incr;
    *_value_bis = value_bis;
    return 0;
}

static int __expand(struct ast_node **ast)
{
    if ((*ast)->value)
    {
        char *value_bis = (*ast)->value;
        if (strchr(value_bis, '(') || strchr(value_bis, ')'))
        {
            if (!strchr(value_bis, '\'') && !strchr(value_bis, '"'))
                return 1;
        }

        size_t incr = 0;
        size_t counter = 0;

        if (__while(&incr, &value_bis, &counter))
            return 1;
        (*ast)->value = value_bis;
    }

    size_t incr = 0;
    int return_code = 0;
    while (incr != (*ast)->children_count)
    {
        return_code = __expand(&((*ast)->children[incr]));
        if (return_code)
            return return_code;
        incr++;
    }
    return 0;
}

struct ast_node *expand(struct ast_node **ast)
{
    int return_code = __expand(ast);
    return expand_exit(ast, return_code);
}
