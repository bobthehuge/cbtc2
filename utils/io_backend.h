#ifndef IO_BACKEND_H
#define IO_BACKEND_H

#include <stdio.h>

struct io_backend
{
    FILE *src;
    char current;
};

struct io_backend *init_io_backend(void);
void free_io_backend(struct io_backend *);
void io_setfile(struct io_backend *, const char *path);
void io_setstream(struct io_backend *, FILE *stream);
void io_setstring(struct io_backend *, char *string);
void io_close(struct io_backend *);
int pop_char(struct io_backend *);

#endif /* ! IO_BACKEND_H */
