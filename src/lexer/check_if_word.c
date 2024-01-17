#include "lexer.h"

int check_if_word(char *token_content, size_t token_size)
{
    if (!token_content)
        return 0;

    if (*token_content == '\'')
    {
        if (*(token_content + token_size - 1) == '\'')
            return 1;
        return 0;
    }
    return 1;
}
