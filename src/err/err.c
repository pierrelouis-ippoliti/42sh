#include "err.h"

#include <execinfo.h>
#include <stdio.h>

void hlog(const char *msg, enum err_degree degree)
{
    switch (degree)
    {
    case LOG:
        fprintf(stderr, "[LOG] %s", msg);
        break;
    case WARN:
        fprintf(stderr, "[WARN] %s", msg);
        break;
    case ERROR:
        fprintf(stderr, "[ERROR] %s", msg);
        break;
    }
}
