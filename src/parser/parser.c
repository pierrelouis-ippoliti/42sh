#include "parser.h"
#include "../lexer/lexer.h"

void wrong_look_ahead(struct lexer *lexer, struct token token)
{
    if (!lexer)
        return;
    if (token.type == ERROR)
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
