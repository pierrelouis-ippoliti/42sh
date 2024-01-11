#include "parser.h"
#include "../err/err.h"

struct ast *parser_exit(enum parser_status parser_status, struct lexer **lexer, struct ast **ast)
{
    if (parser_status == PARSER_OK)
    {
        lexer_free(*lexer);
        return *ast;
    }
    else
    {
        if (*lexer)
            lexer_free(*lexer);
        /*if (*ast)
            ast_free(*ast);*/
        return NULL;
    }
}

/*int wrong_look_ahead(struct lexer *lexer, char *symbol)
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
}*/

/*struct ast *parse(struct lexer *lexer)
{
    if (!lexer)
        return NULL;
}*/

int tester(void)
{
	return (0);
}
