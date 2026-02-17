#ifndef XMALLOC_H
#define XMALLOC_H

#include <stddef.h>

/**
** \brief Allocates memory that cannot fail. Exit on failure.
*/
void *xmalloc(size_t size);

/**
** \brief Allocates and zeros memory that cannot fail. Exit on failure.
*/
void *xcalloc(size_t nmemb, size_t size);

/**
** \brief Reallocates memory that cannot fail. Exit on failure.
*/
void *xrealloc(void *ptr, size_t size);

/**
** \brief Duplicates a string that cannot fail. Exit on failure.
*/
char *xstrdup(const char *str);

/**
** \brief Duplicates a string with len that cannot fail. Exit on failure.
*/
char *xstrndup(const char *str, size_t n);

#endif /* ! XMALLOC_H */
