#include "m_string.h"

#include <string.h>

#include "xmalloc.h"

inline char *m_strapp(char *dst, char *other)
{
    char *tmp = dst;
    m_strapp_r(&tmp, other);
    return tmp;
}

void m_strapp_r(char **dst, char *other)
{
    size_t len1 = strlen(*dst);
    size_t len2 = strlen(other);

    *dst = xrealloc(*dst, len1 + len2 + 1);
    memcpy(*dst + len1, other, len2 + 1);
}
