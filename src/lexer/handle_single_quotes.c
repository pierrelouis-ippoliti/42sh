#include "lexer.h"

size_t handle_single_quotes(void)
{
    size_t incr = 0;
    size_t sq_counter = 0;

    while (incr < g_42sh->buffer_length)
    {
        if (*(g_42sh->buffer + incr) == '\'')
        {
            if (incr == 0)
            {
                size_t incr_bis = incr;
                while (incr_bis != (g_42sh->buffer_length - 1))
                {
                    *(g_42sh->buffer + incr_bis) =
                        *(g_42sh->buffer + incr_bis + 1);
                    incr_bis++;
                }
                *(g_42sh->buffer + incr_bis) = 0;
                g_42sh->buffer_length--;
                incr--;
            }
            else
            {
                if ((*(g_42sh->buffer + incr - 1) == '\\')
                    && ((sq_counter % 2) != 0))
                {
                    size_t incr_bis = incr - 1;
                    while (incr_bis != (g_42sh->buffer_length - 1))
                    {
                        *(g_42sh->buffer + incr_bis) =
                            *(g_42sh->buffer + incr_bis + 1);
                        incr_bis++;
                    }
                    *(g_42sh->buffer + incr_bis) = 0;
                    (g_42sh->buffer_length)--;
                }
            }
        }
        incr++;
    }

    return 0;
}
