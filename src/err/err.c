#include "err.h"

#include <stdarg.h>
#include <stdio.h>

/*
    3 = SHOW LOG, WARN AND ERROR
    2 = SHOW WARN, ERROR
    1 = SHOW ERROR
    0 = NO SHOW
*/

#define LOG_MODE 2

void hlog_func(const char *format, char const *func_name, int line_num,
               enum err_degree degree, ...)
{
    switch (degree)
    {
    case ERR_LOG:
        fprintf(stderr, "\033[1;96m[LOG] ");
        break;
    case ERR_WARN:
        fprintf(stderr, "\033[1;33m[WARN] ");
        break;
    case ERR_ERROR:
        fprintf(stderr, "\033[1;31m[ERROR] ");
        break;
    }
    fprintf(stderr, "%s():%d \033[0m", func_name, line_num);
    va_list args;
    va_start(args, degree);
    vfprintf(stderr, format, args);
    fprintf(stderr, "\n");
    va_end(args);
}
