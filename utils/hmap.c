#include "hmap.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "m_err.h"
#include "xmalloc.h"

#define HASH(key, len) (fnv_1a(key, len))

static uint32_t fnv_1a(const char *key, size_t klen)
{
    if (!key)
        return 0;

    uint32_t hash = 2166136261; // FNV offset basis
    uint32_t prime = 16777619; // FNV prime

    for (size_t i = 0; i < klen; i++)
    {
        hash ^= key[i];
        hash *= prime;
    }

    return hash;
}

struct hmap *hmap_new(size_t len)
{
    struct hmap *res = xmalloc(sizeof(struct hmap));

    res->data = xcalloc(len, sizeof(struct hpair));
    res->cap = 0;
    res->len = len;

    return res;
}

void hmap_free(struct hmap *hmap)
{
    if (hmap)
        free(hmap->data);
    free(hmap);
}

static int hpair_eq(struct hpair *lhs, struct hpair *rhs)
{
    return lhs->hash == rhs->hash && lhs->klen == rhs->klen
        && !memcmp(lhs->key, rhs->key, lhs->klen);
}

static int hpair_empty(struct hpair *pair)
{
    return pair == NULL || (pair->key == NULL && pair->klen == 0);
}

#define PAIR_IDX(hmap, ptr) ((ptr) - (hmap)->data)
#define HGET(hmap, idx) (hmap->data + (idx))

static struct hpair *__hmap_find(struct hmap *hmap, struct hpair *dummy,
                                 struct hpair **last)
{
    if (!hmap)
        return NULL;

    /* size_t idx = dummy->hash % hmap->len; */
    struct hpair *cur = HGET(hmap, dummy->hash % hmap->len);
    struct hpair *prev = cur;

    while (!hpair_empty(cur))
    {
        if (hpair_eq(cur, dummy))
        {
            if (last)
                *last = prev;
            return cur;
        }

        prev = cur;
        cur = cur->next;
    }

    if (last)
        *last = prev;

    return NULL;
}

static struct hpair *__find_slot(struct hmap *hmap, struct hpair *last)
{
    struct hpair *cur = NULL;
    size_t idx = PAIR_IDX(hmap, last);

    for (size_t i = idx; i < hmap->len; i++)
        if (hpair_empty((cur = HGET(hmap, i))))
            return cur;

    for (size_t i = 0; i < idx; i++)
        if (hpair_empty((cur = HGET(hmap, i))))
            return cur;

    return NULL;
}

struct hpair *hmap_find(struct hmap *hmap, char *key, size_t klen)
{
    struct hpair dummy = {
        .key = key,
        .klen = klen,
        .hash = HASH(key, klen),
        .next = NULL,
        .data = NULL,
    };

    return __hmap_find(hmap, &dummy, NULL);
}

void *hmap_get(struct hmap *hmap, char *key, size_t klen)
{
    struct hpair dummy = {
        .key = key,
        .klen = klen,
        .hash = HASH(key, klen),
        .next = NULL,
        .data = NULL,
    };

    struct hpair *found = __hmap_find(hmap, &dummy, NULL);

    if (!found)
        return NULL;

    return found->data;
}

void hmap_expand(struct hmap *hmap)
{
    if (!hmap)
        m_err(4, "Can't hmap_expand NULL");

    struct hpair *oldpairs = hmap->data;
    size_t n = hmap->len;
    hmap->cap = 0;
    hmap->len *= 2;
    hmap->data = xcalloc(hmap->len, sizeof(struct hpair));

    for (size_t i = 0; i < n; i++)
        if (hmap_insert_pair(hmap, oldpairs + i) != H_INSERTED)
            m_err(4, "Can't hmap_expand");

    free(oldpairs);
}

enum hmap_result hmap_insert_pair(struct hmap *hmap, struct hpair *dummy)
{
    if (!hmap)
        m_err(4, "Can't hmap_insert into NULL");

    if (!dummy->key || !dummy->klen)
        m_err(4, "Empty key not allowed");

    if (hmap->cap == hmap->len)
        hmap_expand(hmap);

    struct hpair *prev = NULL;
    struct hpair *cur = __hmap_find(hmap, dummy, &prev);

    if (!hpair_empty(cur))
    {
        cur->data = dummy->data;
        return H_UPDATED;
    }

    cur = __find_slot(hmap, prev);

    if (!cur)
        return H_NONE;

    *cur = *dummy;

    if (prev && prev != cur)
        prev->next = cur;

    hmap->cap++;

    return H_INSERTED;
}

enum hmap_result hmap_insert(struct hmap *hmap, char *key, size_t klen,
                             void *data)
{
    char *keydup = xcalloc(klen, 1);
    memcpy(keydup, key, klen);

    struct hpair dummy = {
        .key = keydup,
        .klen = klen,
        .hash = HASH(keydup, klen),
        .data = data,
    };

    return hmap_insert_pair(hmap, &dummy);
}

enum hmap_result hmap_remove(struct hmap *hmap, char *key, size_t klen,
                             void **data)
{
    struct hpair dummy = {
        .key = key,
        .klen = klen,
        .hash = HASH(key, klen),
        .data = NULL,
    };

    struct hpair *target = __hmap_find(hmap, &dummy, NULL);

    if (!target || !*target->key)
        return H_NONE;

    if (data)
        *data = target->data;

    free(target->key);
    memset(target, 0, sizeof(struct hpair));

    return H_DELETED;
}

void hmap_dump(struct hmap *hmap, void (*printdata)(void *data))
{
    for (size_t i = 0; i < hmap->len; i++)
    {
        if (hmap->data[i].key && hmap->data[i].klen)
        {
            printf("%zu: ", i);
            (*printdata)(hmap->data + i);
            printf("\n");
        }
    }
}

void hmap_clear(struct hmap *hmap)
{
    for (size_t i = 0; i < hmap->len; i++)
        free(hmap->data[i].key);

    free(hmap->data);
    hmap->cap = 0;
    hmap->data = xcalloc(hmap->len, sizeof(struct hpair));
}
