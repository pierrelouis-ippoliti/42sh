#include "lexer.h"

int can_form_operator(char last, char current)
{
    if (last == 0)
    {
        if (current == '&' || current == '|')
            return 1;
        else
            return 0;
    }
    else
    {
        if (last == '&' && current == '&')
            return 1;
        else if (last == '|' && current == '|')
            return 1;
        else
            return 0;
    }
    return 0;
}

int is_third_word_in_case(void)
{
    return 0;
}

int is_third_word_in_for(void)
{
    return 0;
}

// Comme la SCL nous indique que si le WORD match plusieurs regles, il faut appliquer celle avec le plus grand nombre
// J'ai donc implemente a l'envers la categorisation
int categorize_token(char *token_content, int is_first_word)
{
    if (!strcmp(token_content, "!")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_NEGATION;
    else if(!strcmp(token_content, "{")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_OPEN_BRACKET;
    else if(!strcmp(token_content, "}")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_CLOSE_BRACKET;
    else if(!strcmp(token_content, "case")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_CASE;
    else if(!strcmp(token_content, "do")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))
            || is_third_word_in_for()))
        return TOKEN_DO;
    else if(!strcmp(token_content, "done")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_DONE;
    else if(!strcmp(token_content, "elif")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_ELIF;
    else if(!strcmp(token_content, "else")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_ELSE;
    else if(!strcmp(token_content, "esac")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_ESAC;
    else if(!strcmp(token_content, "fi")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_FI;
    else if(!strcmp(token_content, "for")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_FOR;
    else if(!strcmp(token_content, "if")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_IF;
    else if(!strcmp(token_content, "in")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))
            || is_third_word_in_case()
            || is_third_word_in_for()))
        return TOKEN_IN;
    else if(!strcmp(token_content, "then")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_THEN;
    else if(!strcmp(token_content, "until")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_UNTIL;
    else if(!strcmp(token_content, "while")
        && (g42sh->lexer->is_first_word_of_command
            || ((g42sh->lexer->last_word_type != TOKEN_CASE)
                && (g42sh->lexer->last_word_type != TOKEN_FOR)
                && (g42sh->lexer->last_word_type != TOKEN_IN))))
        return TOKEN_WHILE;
    else
        return TOKEN_WORD;
}

struct lexer *update_current_token(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    if (lexer->curr_token.type != TOKEN_UNDEFINED && lexer->curr_token.type != TOKEN_ERROR)
    {
        hfree(lexer->curr_token.value);
        lexer->curr_token.type = TOKEN_UNDEFINED;
    }

    int current = io_peek(lexer->input);
    int last = 0;
    char *token_content = NULL;

    // Est-ce qu'il faut aussi s'arreter quand on a un \n ?
    if (current == EOF)
    {
        size_t length = strlen("END_OF_INPUT");
        token_content = hmalloc(sizeof(char) * (length + 1));
        strcpy(length, token_content);
        *(token_content + strlen("END_OF_INPUT")) = '\0';
        lexer->curr_token.value = token_content;
        lexer->curr_token.type = TOKEN_END_OF_INPUT;
        g42sh->lexer = lexer;
        return lexer;
    }

    while (true)
    {
        int is_quoted = 0;
        int last_part_of_operator = 0;
        int last_part_of_word = 0;
        int incr = 0;
        if (current == EOF)
            break;
        else if (last_part_of_operator && !is_quoted && can_form_operator(last, current))
        {
            hlog("LEXER: completion de l'operateur avec le charactere: %c", ERR_LOG, current);
            current = io_pop(lexer->input);
            g42sh->buffer[incr++] = current;
            last_part_of_operator = 1;
            last_part_of_word = 0;
        }
        else if (last_part_of_operator && !can_form_operator(last, current))
        {
            // Normalement le buffer ne contient qu'un seul character s'il passe par la
            hlog("LEXER: le buffer devrait avoir qu'un seul character: %s", ERR_WARN, g42sh->buffer);
            break;
        }
        else if ((current == '\\' || current == '\'' || current == '\"') && !is_quoted)
        {
            hlog("LEXER: entree dans un token quoted", ERR_LOG, NULL);
            is_quoted = 1;
            current = io_pop(lexer->input);
            last_part_of_operator = 0;
            last_part_of_word = 1;
        }
        else if ((current == '$' || current == '`') && !is_quoted)
        {
            // A completer
        }
        else if (!is_quoted && can_form_operator(0, current))
            break;
        else if (!is_quoted && current == ' ')
        {
            current = io_pop(lexer->input);
            break;
        }
        else if (last_part_of_word)
        {
            current = io_pop(lexer->input);
            g42sh->buffer[incr++] = current;
            last_part_of_operator = 0;
            last_part_of_word = 1;
        }
        else if (current == '#')
        {
            // Je supprime ici tous les commentaires de l'input
            while (current != EOF && current != '\n')
            {
                current = io_pop(lexer->input);
                current = io_peek(lexer->input);
            }
            last_part_of_operator = 0;
            last_part_of_word = 0;
        }
        else
        {
            // Le character est utilise pour debuter un nouveau mot
            hlog("LEXER: starting a new word", ERR_LOG, NULL);
            current = io_pop(lexer->input);
            g42sh->buffer[incr++] = current;
            last_part_of_operator = 0;
            last_part_of_word = 1;
        }
        last = io_peek(lexer->input);
    }

    // Si un nouveau token doit etre reconnu
    if (last != 0 && last != ' ')
    {
        g_42sh->buffer_length = strlen(g42sh->buffer);
        token_content = hmalloc(sizeof(char) * (g42sh->buffer_length + 1));
        strcpy(token_content, g42sh->buffer);
        *(token_content + g42sh->buffer_length) = '\0';
        lexer->curr_token.value = token_content;
        lexer->curr_token.type = categorize_token(token_content);
        // lexer->curr_token.type = evaluate_token_type(token_content);
        g42sh->lexer = lexer;
    }

    return lexer;
}




/*struct lexer *update_current_token(struct lexer *lexer)
{
    if (!lexer)
        return NULL;

    if (lexer->curr_token.type != TOKEN_UNDEFINED
        && lexer->curr_token.type != TOKEN_ERROR)
    {
        hfree(lexer->curr_token.value);
        lexer->curr_token.type = TOKEN_UNDEFINED;
    }

    lexer = clear_spaces(lexer);
    int c = io_peek(lexer->input);
    if (c == EOF)
        return apply_special_character(lexer, "END_OF_INPUT");
    else if (c == '#')
        return apply_special_character(lexer, "#");
    else if (c == '\n')
        return apply_special_character(lexer, "\n");
    else if (c == ';')
        return apply_special_character(lexer, ";");
    else if (c == '|')
        return apply_special_character(lexer, "|");
    else if (c == '<' || c == '>')
        return apply_redir(lexer, c);
    else
        return apply_word(lexer, c);
}*/
