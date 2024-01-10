#ifndef HERR_H
#define HERR_H

enum err_degree
{
    ERR_LOG,
    ERR_WARN,
    ERR_ERROR
};

#define DEGREES ((char const *[]){ "LOG", "WARN", "ERROR" })

/*
    Works like printf but with a special syntax and onto stderr
*/
void hlog_func(const char *format, char const *func_name, int line_num,
               enum err_degree degree, ...);

#define hlog(format, degree, ...)                                              \
    hlog_func(format, __func__, __LINE__, degree, __VA_ARGS__)

#endif /* ! HERR_H */
