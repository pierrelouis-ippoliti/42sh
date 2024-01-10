#include "parser.h"

#include "../err/err.h"

void wrong_look_ahead(struct lexer *lexer, char *symbol)
{
    if (!lexer)
    {
        hlog("lexer null", ERR_ERROR, NULL);
        return;
    }
    if (!symbol)
        return;
    // Use hlog from Louis to print error
}

/*struct ast *parse(struct lexer *lexer)
{
    if (!lexer)
        return NULL;
}*/

int tester(void)
{
    return (0);
}
