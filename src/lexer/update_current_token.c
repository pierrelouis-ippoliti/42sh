#include "lexer.h"

int can_form_operator(char last, char current)
{
    if (last == 0)
    {
        if (current == '&' || current == '|' || current == ';' || current == '<' || current == '>')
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
        else if (last == ';' && current == ';')
            return 1;
        else if (last == '<' && current == '<')
            return 1;
        else if (last == '>' && current == '>')
            return 1;
        else if (last == '<' && current == '>')
            return 1;
        else if (last == '<' && current == '&')
            return 1;
        else if (last == '>' && current == '&')
            return 1;
        else if (last == '<' && current == '-')
            return 1;
        else if (last == '>' && current == '|')
            return 1;
        else
            return 0;
    }
    return 0;
}

int categorize_token(char *token_content)
{
    if (!strcmp(token_content, ""))
        return TOKEN_UNDEFINED;
    else if (!strcmp(token_content, "!"))
        return TOKEN_NEGATION;
    else if(!strcmp(token_content, "{"))
        return TOKEN_OBRACKET;
    else if(!strcmp(token_content, "}"))
        return TOKEN_CBRACKET;
    else if(!strcmp(token_content, "case"))
        return TOKEN_CASE;
    else if(!strcmp(token_content, "do"))
        return TOKEN_DO;
    else if(!strcmp(token_content, "done"))
        return TOKEN_DONE;
    else if(!strcmp(token_content, "elif"))
        return TOKEN_ELIF;
    else if(!strcmp(token_content, "else"))
        return TOKEN_ELSE;
    else if(!strcmp(token_content, "esac"))
        return TOKEN_ESAC;
    else if(!strcmp(token_content, "fi"))
        return TOKEN_FI;
    else if(!strcmp(token_content, "for"))
        return TOKEN_FOR;
    else if(!strcmp(token_content, "if"))
        return TOKEN_IF;
    else if(!strcmp(token_content, "in"))
        return TOKEN_IN;
    else if(!strcmp(token_content, "then"))
        return TOKEN_THEN;
    else if(!strcmp(token_content, "until"))
        return TOKEN_UNTIL;
    else if(!strcmp(token_content, "while"))
        return TOKEN_WHILE;

    else if(!strcmp(token_content, "&"))
        return TOKEN_AND;
    else if(!strcmp(token_content, "&&"))
        return TOKEN_AND_IF;
    else if(!strcmp(token_content, "|"))
        return TOKEN_OR;
    else if(!strcmp(token_content, "||"))
        return TOKEN_OR_IF;
    else if(!strcmp(token_content, ";"))
        return TOKEN_SEMI;
    else if(!strcmp(token_content, ";;"))
        return TOKEN_DSEMI;
    else if(!strcmp(token_content, "<"))
        return TOKEN_LESS;
    else if(!strcmp(token_content, "<<"))
        return TOKEN_DLESS;
    else if(!strcmp(token_content, ">"))
        return TOKEN_GREAT;
    else if(!strcmp(token_content, ">>"))
        return TOKEN_DGREAT;
    else if(!strcmp(token_content, "<&"))
        return TOKEN_LESSAND;
    else if(!strcmp(token_content, ">&"))
        return TOKEN_GREATAND;
    else if(!strcmp(token_content, "<>"))
        return TOKEN_LESSGREAT;
    else if(!strcmp(token_content, "<<-"))
        return TOKEN_DLESSDASH;
    else if(!strcmp(token_content, ">|"))
        return TOKEN_CLOBBER;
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
        lexer->curr_token.value = NULL;
        lexer->curr_token.type = TOKEN_UNDEFINED;
    }

    int current = io_peek(lexer->input);
    int last = 0;
    int incr = 0;
    int is_quoted = 0;
    int last_part_of_operator = 0;
    int last_part_of_word = 0;
    char *token_content = NULL;

    // Est-ce qu'il faut aussi s'arreter quand on a un \n ?
    if (current == EOF)
    {
        size_t length = strlen("END_OF_INPUT");
        token_content = hmalloc(sizeof(char) * (length + 1));
        strcpy(token_content, g_42sh->buffer);
        *(token_content + length) = '\0';
        lexer->curr_token.value = token_content;
        lexer->curr_token.type = TOKEN_EOI;
        g_42sh->lexer = lexer;
        return lexer;
    }

    while (1)
    {
        if (current == EOF)
            break;
        else if (last_part_of_operator && !is_quoted && can_form_operator(last, current))
        {
            hlog("LEXER: completion de l'operateur avec le charactere: %c", ERR_LOG, current);
            current = io_pop(lexer->input);
            g_42sh->buffer[incr++] = current;
            last_part_of_operator = 1;
            last_part_of_word = 0;
        }
        else if (last_part_of_operator && !can_form_operator(last, current))
        {
            // Normalement le buffer ne contient qu'un seul character s'il passe par la
            hlog("LEXER: le buffer devrait avoir qu'un seul character: %s", ERR_WARN, g_42sh->buffer);
            io_pop(lexer->input);
            break;
        }
        else if ((current == '\\' || current == '\'' || current == '\"') && !is_quoted)
        {
            hlog("LEXER: entree dans un token quoted", ERR_LOG, NULL);
            is_quoted = 1;
            current = io_pop(lexer->input);
            g_42sh->buffer[incr++] = current;
            last_part_of_operator = 0;
            last_part_of_word = 1;
        }
        else if ((current == '$' || current == '`') && !is_quoted)
        {
            hlog("LEXER: le token est un dollars ou un backquote sans etre quoted", ERR_LOG, NULL);
            // A completer
        }
        else if (!is_quoted && can_form_operator(0, current))
        {
            hlog("LEXER: le character %c peut former un operator", ERR_LOG, NULL);
            last_part_of_operator = 1;
            last_part_of_word = 0;
            // current = io_pop(lexer->input);
            // g_42sh->buffer[incr++] = current;
            break;
        }
        else if (!is_quoted && isblank(current))
        {
            hlog("LEXER: le token n'est pas quoted et est un ' '", ERR_LOG, NULL);
            io_pop(lexer->input);
            break;
        }
        else if (last_part_of_word)
        {
            hlog("LEXER: le token fait parti d'un mot", ERR_LOG, NULL);
            current = io_pop(lexer->input);
            g_42sh->buffer[incr++] = current;
            last_part_of_operator = 0;
            last_part_of_word = 1;
        }
        else if (current == '#')
        {
            hlog("LEXER: le token est un # et donc un debut de commentaire", ERR_LOG, NULL);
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
            hlog("LEXER: starting a new word with character: %c and incr : %d", ERR_LOG, current, incr);
            current = io_pop(lexer->input);
            g_42sh->buffer[incr++] = current;
            last_part_of_operator = 0;
            last_part_of_word = 1;
        }
        last = current;
        current = io_peek(lexer->input);
    }

    // Si un nouveau token doit etre reconnu
    if (last != 0 && last != ' ')
    {
        g_42sh->buffer_length = strlen(g_42sh->buffer);
        token_content = hmalloc(sizeof(char) * (g_42sh->buffer_length + 1));
        strcpy(token_content, g_42sh->buffer);
        *(token_content + g_42sh->buffer_length) = '\0';
        lexer->curr_token.value = token_content;
        lexer->curr_token.type = categorize_token(token_content);
        // lexer->curr_token.type = evaluate_token_type(token_content);
        g_42sh->lexer = lexer;
        return lexer;
    }
    else
        return update_current_token(lexer);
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
