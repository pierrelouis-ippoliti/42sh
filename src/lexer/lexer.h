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

enum token_type
{
    TOKEN_IF, //                if
    TOKEN_THEN, //              then
    TOKEN_ELIF, //              elif
    TOKEN_OR_IF, // ||
    TOKEN_AND_IF, // &&
    TOKEN_ELSE, //              else
    TOKEN_FI, //                fi
    TOKEN_SEMICOLON, //         ;
    TOKEN_BACKSLASHN, //        '\n'
    TOKEN_PIPE, //              |
    TOKEN_NEGATION, //          !
    TOKEN_WORD, //              [a-zA-Z0-9]+
    TOKEN_IONUMBER, //          [0-9]
    TOKEN_OUTPUT, //            >
    TOKEN_INPUT, //            <
    TOKEN_CONCA_OUTPUT, //     >>
    TOKEN_NOCLOBBER, //      <<
    TOKEN_DUP_OUTPUT, //       >&
    TOKEN_DUP_INPUT, //        <&
    TOKEN_READ_WRITE, //       <>
    TOKEN_END_OF_INPUT, //     'EOF'
    TOKEN_ERROR, //            (!error)
    TOKEN_UNDEFINED //         (undefined)
};

#define TOKENS                                                                 \
    ((char const *[]){ [TOKEN_IF] = "if",                                      \
                       [TOKEN_THEN] = "then",                                  \
                       [TOKEN_ELIF] = "elif",                                  \
                       [TOKEN_ELSE] = "else",                                  \
                       [TOKEN_FI] = "fi",                                      \
                       [TOKEN_OR_IF] = "||",                                   \
                       [TOKEN_AND_IF] = "&&",                                  \
                       [TOKEN_SEMICOLON] = ";",                                \
                       [TOKEN_BACKSLASHN] = "\\n",                             \
                       [TOKEN_PIPE] = "|",                                     \
                       [TOKEN_NEGATION] = "!",                                 \
                       [TOKEN_WORD] = "word",                                  \
                       [TOKEN_IONUMBER] = "ionumber",                          \
                       [TOKEN_END_OF_INPUT] = "(eof)",                         \
                       [TOKEN_OUTPUT] = ">",                                   \
                       [TOKEN_INPUT] = "<",                                    \
                       [TOKEN_CONCA_OUTPUT] = ">>",                            \
                       [TOKEN_NOCLOBBER] = ">|",                               \
                       [TOKEN_DUP_OUTPUT] = ">&",                              \
                       [TOKEN_DUP_INPUT] = "<&",                               \
                       [TOKEN_READ_WRITE] = "<>",                              \
                       [TOKEN_ERROR] = "(!error)",                             \
                       [TOKEN_UNDEFINED] = "(undefined)" })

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

struct lexer *update_current_token(struct lexer *lexer);
struct lexer *apply_redir(struct lexer *lexer, int c);
struct lexer *apply_word(struct lexer *lexer, int c);
size_t handle_single_quotes(void);
struct lexer *apply_special_character(struct lexer *lexer, char *string);
struct lexer *clear_spaces(struct lexer *lexer);
int evaluate_token_type(char *token_content, size_t token_size);
int check_if_word(char *token_content, size_t token_size);

#include "../main/shell.h"

#endif /* ! LEXER_H */
