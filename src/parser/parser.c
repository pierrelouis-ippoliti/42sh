#include "parser.h"
#include "../err/err.h"

int wrong_look_ahead(struct lexer *lexer, char *symbol)
{
    if (!lexer)
    {
        hlog("lexer null", ERR_ERROR, NULL);
        return 1;
    }
    if (!symbol)
        return 1;

    hlog("No rule matched to non-terminal '%s' can generate look-ahead '%s'.", ERROR, symbol, lexer->curr_token->value);
    return 2;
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
