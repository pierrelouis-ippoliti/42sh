#include "lexer.h"

int evaluate_token_type(char *token_content, size_t token_size)
{
    if (!token_content)
        return TOKEN_ERROR;

    if (!strcmp(token_content, "END_OF_INPUT"))
        return TOKEN_END_OF_INPUT;
    else if (!strcmp(token_content, "if"))
        return TOKEN_IF;
    else if (!strcmp(token_content, "then"))
        return TOKEN_THEN;
    else if (!strcmp(token_content, "elif"))
        return TOKEN_ELIF;
    else if (!strcmp(token_content, "else"))
        return TOKEN_ELSE;
    else if (!strcmp(token_content, "fi"))
        return TOKEN_FI;
    else if (!strcmp(token_content, ";"))
        return TOKEN_SEMICOLON;
    else if (!strcmp(token_content, "\n"))
        return TOKEN_BACKSLASHN;
    else if (!strcmp(token_content, "||"))
        return TOKEN_OR_IF;
    else if (!strcmp(token_content, "&&"))
        return TOKEN_AND_IF;
    else if (!strcmp(token_content, "|"))
        return TOKEN_PIPE;
    else if (!strcmp(token_content, "!"))
        return TOKEN_NEGATION;
    else if (!strcmp(token_content, "END_OF_INPUT"))
        return TOKEN_END_OF_INPUT;
    else if (!strcmp(token_content, ">"))
        return TOKEN_OUTPUT;
    else if (!strcmp(token_content, "<"))
        return TOKEN_INPUT;
    else if (!strcmp(token_content, ">>"))
        return TOKEN_CONCA_OUTPUT;
    else if (!strcmp(token_content, ">|"))
        return TOKEN_NOCLOBBER;
    else if (!strcmp(token_content, ">&"))
        return TOKEN_DUP_OUTPUT;
    else if (!strcmp(token_content, "<&"))
        return TOKEN_DUP_INPUT;
    else if (!strcmp(token_content, "<>"))
        return TOKEN_READ_WRITE;
    else if (!strcmp(token_content, "><"))
        return TOKEN_ERROR;
    else if (check_if_word(token_content, token_size))
        return TOKEN_WORD;
    else
        return TOKEN_ERROR;
}
