#define _POSIX_C_SOURCE 200809L

#include "io_backend.h"

#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "m_err.h"
#include "xmalloc.h"

struct io_backend *init_io_backend(void)
{
    struct io_backend *res = xcalloc(1, sizeof(struct io_backend));
    res->current = EOF;
    return res;
}

void free_io_backend(struct io_backend *iob)
{
    io_close(iob);
    free(iob);
}

void io_setfile(struct io_backend *iob, const char *path)
{
    if (iob->src)
        fclose(iob->src);

    if ((iob->src = fopen(path, "r")) == NULL)
        m_err(127, "Couldn't open '%s'\n", path);
}

void io_setstream(struct io_backend *iob, FILE *stream)
{
    if (iob->src)
        fclose(iob->src);

    iob->src = stream;
}

void io_setstring(struct io_backend *iob, char *string)
{
    if (iob->src)
        fclose(iob->src);

    iob->src = fmemopen(string, strlen(string), "r");
}

void io_close(struct io_backend *iob)
{
    fclose(iob->src);
}

int pop_char(struct io_backend *iob)
{
    if (iob->src)
        return fgetc(iob->src);

    return EOF;
}

int peek_char(struct io_backend *iob)
{
    if (iob->current == -1)
        pop_char(iob);
    return iob->current;
}
