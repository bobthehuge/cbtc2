#define _POSIX_C_SOURCE 200809L

#include "xmalloc.h"

#include <stdlib.h>
#include <string.h>

#include "m_err.h"

void *xmalloc(size_t size)
{
    void *res = malloc(size);

    if (!res)
        m_err(4, "Can't xmalloc %zu bytes\n", size);

    return res;
}

void *xcalloc(size_t nmemb, size_t size)
{
    void *res = calloc(nmemb, size);

    if (!res)
        m_err(4, "Can't xcalloc %zu bytes\n", nmemb * size);

    return res;
}

void *xrealloc(void *ptr, size_t size)
{
    void *res = realloc(ptr, size);

    if (!res)
        m_err(4, "Can't xrealloc %zu bytes\n", size);

    return res;
}

char *xstrdup(const char *str)
{
    char *res = strdup(str);

    if (!res)
        m_err(4, "Can't xstrdup \"%s\"\n", str);

    return res;
}

char *xstrndup(const char *str, size_t n)
{
    char *res = strndup(str, n);

    if (!res)
        m_err(4, "Can't xstrdup \"%s\"\n", str);

    return res;
}
