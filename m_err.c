#include "m_err.h"

#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>

void m_vlog(const char *fmt, va_list args)
{
    vfprintf(stderr, fmt, args);
}

void m_log(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    m_vlog(fmt, args);
    va_end(args);
}

void m_err(int code, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    m_vlog(fmt, args);
    fputc('\n', stderr);
    _exit(code);
}
