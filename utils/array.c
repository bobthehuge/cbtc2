#include "array.h"

#include <stdlib.h>
#include <string.h>

#include "xmalloc.h"

struct array *array_new(size_t basecap)
{
    struct array *arr = xmalloc(sizeof(struct array));
    arr->data = xcalloc(basecap, sizeof(void *));
    arr->cap = basecap;
    arr->len = 0;

    return arr;
}

int array_resize(struct array *arr, size_t size)
{
    if (!arr)
        return 0;

    arr->data = xrealloc(arr->data, size * sizeof(void *));
    arr->cap = size;

    if (arr->len > size)
        arr->len = size;

    return 1;
}

int array_push(struct array *arr, void *ptr)
{
    if (!arr)
        return 0;

    if (arr->len == arr->cap)
        array_resize(arr, arr->cap * 2);

    arr->data[arr->len++] = ptr;

    return 1;
}

int array_push_front(struct array *arr, void *ptr)
{
    if (!arr)
        return 0;

    if (arr->len == arr->cap)
        array_resize(arr, arr->cap * 2);

    memmove(arr->data + 1, arr->data, (arr->len++) * sizeof(void *));
    arr->data[0] = ptr;

    return 1;
}

void *array_pop(struct array *arr)
{
    if (!arr || !arr->data || !arr->len)
        return NULL;

    return arr->data[--arr->len];
}

void *array_pop_front(struct array *arr)
{
    if (!arr || !arr->data || !arr->len)
        return NULL;

    void *res = arr->data[0];

    if (arr->len > 1)
        memmove(arr->data, arr->data + 1, (arr->len - 1) * sizeof(void *));

    arr->len--;

    return res;
}

void array_free(struct array *arr)
{
    if (arr)
        free(arr->data);
    free(arr);
}

void *array_peak(struct array *arr)
{
    if (!arr || !arr->data || !arr->len)
        return NULL;
    return arr->data[arr->len - 1];
}

void array_append_all(struct array *dst, struct array *src)
{
    if (!dst || !src || !dst->data || !src->data)
        return;

    if (dst->cap < dst->len + src->len)
        array_resize(dst, dst->len + src->len);

    memcpy(dst->data + dst->len, src->data, src->len * sizeof(void *));
    dst->len += src->len;
}
