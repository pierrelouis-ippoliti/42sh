#include "err.h"

#include <stdio.h>

void hlog(const char *msg, enum err_degree degree)
{
    switch (degree)
    {
    case LOG:
        fprintf(stderr, "[LOG] %p : %s", __builtin_return_address(1), msg);
        break;
    case WARN:
        fprintf(stderr, "[WARN] %p : %s", __builtin_return_address(1), msg);
        break;
    case ERROR:
        fprintf(stderr, "[ERROR] %p : %s", __builtin_return_address(1), msg);
        break;
    }
}
