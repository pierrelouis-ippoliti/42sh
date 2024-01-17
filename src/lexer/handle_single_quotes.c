#include "lexer.h"

size_t handle_single_quotes(void)
{
    size_t incr = 0;
    size_t sq_counter = 0;
    size_t in_sq = 0;
    char last = 0;
    while (incr < g_42sh->buffer_length)
    {
        if (*(g_42sh->buffer + incr) == '\'')
        {
            if (!in_sq && (incr > 0) && (last == '\\'))
            {
                last = *(g_42sh->buffer + incr);
                sq_counter++;
            }
            else
            {
                last = *(g_42sh->buffer + incr);
                size_t incr_bis = incr;
                while (incr_bis != (g_42sh->buffer_length - 1))
                {
                    *(g_42sh->buffer + incr_bis) =
                        *(g_42sh->buffer + incr_bis + 1);
                    incr_bis++;
                }
                *(g_42sh->buffer + incr_bis) = 0;
                (g_42sh->buffer_length)--;
                incr--;
                sq_counter++;
            }
            if (!in_sq && last != '\\')
                in_sq = 1;
            else
                in_sq = 0;
        }
        else if (*(g_42sh->buffer + incr) == '\\')
        {
            last = *(g_42sh->buffer + incr);
            if (!in_sq)
            {
                size_t incr_bis = incr;
                while (incr_bis != (g_42sh->buffer_length - 1))
                {
                    *(g_42sh->buffer + incr_bis) =
                        *(g_42sh->buffer + incr_bis + 1);
                    incr_bis++;
                }
                *(g_42sh->buffer + incr_bis) = 0;
                (g_42sh->buffer_length)--;
                incr--;
            }
        }
        incr++;
    }
    return sq_counter;
}
