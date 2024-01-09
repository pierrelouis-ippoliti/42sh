#ifndef HERR_H
#define HERR_H

enum err_degree
{
    LOG,
    WARN,
    ERROR
};

void hlog(const char *msg, enum err_degree degree);

#endif
