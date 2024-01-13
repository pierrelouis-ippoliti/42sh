#include "err.h"

#include <stdarg.h>
#include <stdio.h>

/*
    3 = SHOW LOG, WARN AND ERROR
    2 = SHOW WARN, ERROR
    1 = SHOW ERROR
    0 = NO SHOW
*/

#define LOG_MODE 0

void hlog_func(const char *format, char const *func_name, int line_num,
               enum err_degree degree, ...)
{
    if (LOG_MODE != 0)
    {
        switch (degree)
        {
        case ERR_LOG:
            if (LOG_MODE == 3)
                fprintf(stderr, "\033[1;96m[LOG] ");
            else
                return;
            break;
        case ERR_WARN:
            if (LOG_MODE >= 2)
                fprintf(stderr, "\033[1;33m[WARN] ");
            else
                return;
            break;
        case ERR_ERROR:
            if (LOG_MODE >= 1)
                fprintf(stderr, "\033[1;31m[ERROR] ");
            else
                return;
            break;
        }
        fprintf(stderr, "%s():%d \033[0m", func_name, line_num);
        va_list args;
        va_start(args, degree);
        vfprintf(stderr, format, args);
        fprintf(stderr, "\n");
        va_end(args);
    }
}
