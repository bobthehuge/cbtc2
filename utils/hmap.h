#ifndef HMAP_H
#define HMAP_H

#include <stddef.h>

struct hpair
{
    char *key;
    size_t klen;
    size_t hash;
    struct hpair *next;
    void *data;
};

struct hmap
{
    size_t cap;
    size_t len;
    struct hpair *data;
};

enum hmap_result
{
    H_NONE = 0,
    H_INSERTED,
    H_UPDATED,
    H_DELETED
};

#define hmap_insert_str(map, str, data)                                        \
    (hmap_insert(map, str, strlen(str), data))

struct hmap *hmap_new(size_t len);

void hmap_free(struct hmap *hmap);
void hmap_expand(struct hmap *hmap);

enum hmap_result hmap_insert_pair(struct hmap *hmap, struct hpair *dummy);
enum hmap_result hmap_insert(struct hmap *hmap, char *key, size_t klen,
                             void *data);
struct hpair *hmap_find(struct hmap *hmap, char *key, size_t klen);
void *hmap_get(struct hmap *hmap, char *key, size_t klen);
enum hmap_result hmap_remove(struct hmap *hmap, char *key, size_t klen,
                             void **data);
void hmap_dump(struct hmap *hmap, void (*printdata)(void *data));
void hmap_clear(struct hmap *hmap);

#endif /* ! HMAP_H */
