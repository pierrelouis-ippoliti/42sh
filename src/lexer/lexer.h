#ifndef LEXER_H
#define LEXER_H

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../err/err.h"
#include "../hmap/hmap.h"
#include "../io_backend/io_backend.h"
#include "../vector/vector.h"

enum token_type
{
    // OPERATORS
    TOKEN_AND,
    TOKEN_AND_IF,
    TOKEN_OR,
    TOKEN_OR_IF,
    TOKEN_SEMI,
    TOKEN_DSEMI,
    TOKEN_LESS,
    TOKEN_DLESS,
    TOKEN_GREAT,
    TOKEN_DGREAT,
    TOKEN_LESSAND,
    TOKEN_GREATAND,
    TOKEN_LESSGREAT,
    TOKEN_DLESSDASH,
    TOKEN_CLOBBER,

    TOKEN_WORD,
    TOKEN_ASSIGNMENT_WORD,
    TOKEN_NAME,
    TOKEN_NEWLINE,
    TOKEN_IONUMBER,

    TOKEN_WHILE,
    TOKEN_UNTIL,
    TOKEN_DO,
    TOKEN_DONE,
    TOKEN_FOR,
    TOKEN_IN,

    TOKEN_ERROR,
    TOKEN_UNDEFINED,
    TOKEN_EOI
};

#define TOKENS                                                                 \
    ((char const *[]){                                                         \
        [TOKEN_AND] = "&",                                                     \
        [TOKEN_AND_IF] = "&&",                                                 \
        [TOKEN_OR] = "|",                                                      \
        [TOKEN_OR_IF] = "||",                                                  \
        [TOKEN_SEMI] = ";",                                                    \
        [TOKEN_DSEMI] = ";;",                                                  \
        [TOKEN_LESS] = "<",                                                    \
        [TOKEN_DLESS] = "<<",                                                  \
        [TOKEN_GREAT] = ">",                                                   \
        [TOKEN_DGREAT] = ">>",                                                 \
        [TOKEN_LESSAND] = "<&",                                                \
        [TOKEN_GREATAND] = ">&",                                               \
        [TOKEN_LESSGREAT] = "<>",                                              \
        [TOKEN_DLESSDASH] = "<<-",                                             \
        [TOKEN_CLOBBER] = ">|",                                                \
        [TOKEN_WORD] = "word",                                                 \
        [TOKEN_ASSIGNMENT_WORD] = "assignment word",                           \
        [TOKEN_NAME] = "name",                                                 \
        [TOKEN_NEWLINE] = "newline",                                           \
        [TOKEN_IONUMBER] = "ionumber",                                         \
        [TOKEN_WHILE] = "while",                                               \
        [TOKEN_UNTIL] = "until",                                               \
        [TOKEN_DO] = "do",                                                     \
        [TOKEN_DONE] = "done",                                                 \
        [TOKEN_FOR] = "for",                                                   \
        [TOKEN_IN] = "in",                                                     \
        [TOKEN_ERROR] = "error",                                               \
        [TOKEN_UNDEFINED] = "undefined",                                       \
        [TOKEN_EOI] = "end_of_input",                                          \
    })

struct token
{
    enum token_type type;
    char *value;
};

struct lexer
{
    struct token curr_token;
    struct io_backend *input;
};

/*
 * Initiate struct lexer
 * Set:
 *      - curr_token.type = UNDEFINED
 *      - input
 */
struct lexer *lexer_init(struct io_backend *input);

/*
 * Destroy struct lexer
 */
void lexer_free(struct lexer *lexer);

/*
 * Returns the very next token to arrive from input stream (without increment)
 */
struct token lexer_peek(struct lexer *lexer);

/*
 * Returns the very next token to arrive from input stream (whith increment)
 */
struct token lexer_pop(struct lexer *lexer);

void pretty_print_token(struct token token);

// Private functions

struct lexer *token_recognition(struct lexer *lexer);
int categorize_token(char *token_content, struct lexer *lexer);

#include "../main/shell.h"

#endif /* ! LEXER_H */
