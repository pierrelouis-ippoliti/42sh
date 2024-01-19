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

/*enum token_type
{
    TOKEN_IF = 0, //                if
    TOKEN_THEN = 1, //              then
    TOKEN_ELIF = 2, //              elif
    TOKEN_ELSE = 3, //              else
    TOKEN_FI = 4, //                fi
    TOKEN_SEMICOLON = 5, //         ;
    TOKEN_BACKSLASHN = 6, //        '\n'
    TOKEN_PIPE = 7, //              |
    TOKEN_NEGATION = 8, //          !
    TOKEN_WORD = 9, //              [a-zA-Z0-9]+
    TOKEN_IONUMBER = 10, //          [0-9]
    TOKEN_OUTPUT = 11, //            >
    TOKEN_INPUT = 12, //            <
    TOKEN_CONCA_OUTPUT = 13, //     >>
    TOKEN_NOCLOBBER = 14, //      <<
    TOKEN_DUP_OUTPUT = 15, //       >&
    TOKEN_DUP_INPUT = 16, //        <&
    TOKEN_READ_WRITE = 17, //       <>
    TOKEN_END_OF_INPUT = 18, //     'EOF'
    TOKEN_ERROR = 19, //            (!error)
    TOKEN_UNDEFINED = 20 //         (undefined)
};*/

enum token_type
{
    // RESERVED WORDS
    TOKEN_NEGATION,
    TOKEN_OBRACKET,
    TOKEN_CBRACKET,
    TOKEN_CASE,
    TOKEN_DO,
    TOKEN_DONE,
    TOKEN_ELIF,
    TOKEN_ELSE,
    TOKEN_ESAC,
    TOKEN_FI,
    TOKEN_FOR,
    TOKEN_IF,
    TOKEN_IN,
    TOKEN_THEN,
    TOKEN_UNTIL,
    TOKEN_WHILE,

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
    TOKEN_ERROR,
    TOKEN_UNDEFINED,
    TOKEN_EOI
};

/*#define TOKENS                                                                 \
    ((char const *[]){ [TOKEN_IF] = "if",                                      \
                       [TOKEN_THEN] = "then",                                  \
                       [TOKEN_ELIF] = "elif",                                  \
                       [TOKEN_ELSE] = "else",                                  \
                       [TOKEN_FI] = "fi",                                      \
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
*/

#define TOKENS                                                                  \
    ((char const *[]){  [TOKEN_NEGATION] = "!",                                 \
                        [TOKEN_OBRACKET] = "{",                                 \
                        [TOKEN_CBRACKET] = "}",                                 \
                        [TOKEN_CASE] = "case",                                  \
                        [TOKEN_DO] = "do",                                      \
                        [TOKEN_DONE] = "done",                                  \
                        [TOKEN_ELIF] = "elif",                                  \
                        [TOKEN_ELSE] = "else",                                  \
                        [TOKEN_ESAC] = "esac",                                  \
                        [TOKEN_FI] = "fi",                                      \
                        [TOKEN_FOR] = "for",                                    \
                        [TOKEN_IF] = "if",                                      \
                        [TOKEN_IN] = "in",                                      \
                        [TOKEN_THEN] = "then",                                  \
                        [TOKEN_UNTIL] = "until",                                \
                        [TOKEN_WHILE] = "while",                                \
                        [TOKEN_AND] = "&",                                      \
                        [TOKEN_AND_IF] = "&&",                                  \
                        [TOKEN_OR] = "|",                                       \
                        [TOKEN_OR_IF] = "||",                                   \
                        [TOKEN_SEMI] = ";",                                     \
                        [TOKEN_DSEMI] = ";;",                                   \
                        [TOKEN_LESS] = "<",                                     \
                        [TOKEN_DLESS] = "<<",                                   \
                        [TOKEN_GREAT] = ">",                                    \
                        [TOKEN_DGREAT] = ">>",                                  \
                        [TOKEN_LESSAND] = "<&",                                 \
                        [TOKEN_GREATAND] = ">&",                                \
                        [TOKEN_LESSGREAT] = "<>",                               \
                        [TOKEN_DLESSDASH] = "<<-",                              \
                        [TOKEN_CLOBBER] = ">|",                                 \
                        [TOKEN_WORD] = "word",                                  \
                        [TOKEN_ASSIGNMENT_WORD] = "assignment word",            \
                        [TOKEN_NAME] = "name",                                  \
                        [TOKEN_NEWLINE] = "newline",                            \
                        [TOKEN_IONUMBER] = "ionumber",                          \
                        [TOKEN_ERROR] = "error",                                \
                        [TOKEN_UNDEFINED] = "undefined",                        \
                        [TOKEN_EOI] = "end_of_input",                           \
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

struct lexer *update_current_token(struct lexer *lexer);
struct lexer *apply_redir(struct lexer *lexer, int c);
struct lexer *apply_word(struct lexer *lexer, int c);
size_t handle_single_quotes(void);
struct lexer *apply_special_character(struct lexer *lexer, char *string);
struct lexer *clear_spaces(struct lexer *lexer);
int categorize_token(char *token_content);
int check_if_word(char *token_content, size_t token_size);

#include "../main/shell.h"

#endif /* ! LEXER_H */

