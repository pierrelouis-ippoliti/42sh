#include "lexer.h"

static int is_ionumber(char *token_content, struct lexer *lexer)
{
    if (!token_content)
        return 0;

    while (*token_content != 0)
    {
        if (!isdigit(*token_content))
            return 0;
        token_content++;
    }

    int next_character = io_peek(lexer->input);
    if (next_character == '<' || next_character == '>')
        return 1;
    return 0;
}

static int contain_parenthesis(char *token_content)
{
    if (!strchr(token_content, '(') || !strchr(token_content, ')'))
        return 0;
    return 1;
}

static int __categorize_token(char *token_content)
{
    if (!strcmp(token_content, "&"))
        return TOKEN_AND;
    else if (!strcmp(token_content, "&&"))
        return TOKEN_AND_IF;
    else if (!strcmp(token_content, "|"))
        return TOKEN_OR;
    else if (!strcmp(token_content, "||"))
        return TOKEN_OR_IF;
    else if (!strcmp(token_content, ";"))
        return TOKEN_SEMI;
    else if (!strcmp(token_content, ";;"))
        return TOKEN_DSEMI;
    else if (!strcmp(token_content, "<"))
        return TOKEN_LESS;
    else if (!strcmp(token_content, "<<"))
        return TOKEN_DLESS;
    else if (!strcmp(token_content, ">"))
        return TOKEN_GREAT;
    else if (!strcmp(token_content, ">>"))
        return TOKEN_DGREAT;
    else if (!strcmp(token_content, "<&"))
        return TOKEN_LESSAND;
    else if (!strcmp(token_content, ">&"))
        return TOKEN_GREATAND;
    else if (!strcmp(token_content, "<>"))
        return TOKEN_LESSGREAT;
    return -1;
}

int categorize_token(char *token_content, struct lexer *lexer)
{
    int result = __categorize_token(token_content);
    if (result >= 0)
        return result;
    if (!strcmp(token_content, "<<-"))
        return TOKEN_DLESSDASH;
    else if (!strcmp(token_content, ">|"))
        return TOKEN_CLOBBER;
    else if (!strcmp(token_content, "\n"))
        return TOKEN_NEWLINE;
    else if (!strcmp(token_content, "END_OF_INPUT"))
        return TOKEN_EOI;
    else if (is_ionumber(token_content, lexer))
        return TOKEN_IONUMBER;
    else if (contain_parenthesis(token_content))
        return TOKEN_ERROR;
    else
        return TOKEN_WORD;
}
