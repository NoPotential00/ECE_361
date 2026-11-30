#include "ht.h"
#include <stdlib.h>

struct node {
    int key;
    size_t count;
    struct node *next;
};

struct ht {
    size_t nbuckets;
    size_t size;
    struct node **buckets;
};

ht_t *ht_create(size_t nbuckets)
{
    ht_t *t;
    if (nbuckets == 0) return NULL;
    t = malloc(sizeof *t);
    if (t == NULL) return NULL;
    t->buckets = calloc(nbuckets, sizeof *t->buckets);
    if (t->buckets == NULL) {
        free(t);
        return NULL;
    }
    t->nbuckets = nbuckets;
    t->size = 0;
    return t;
}

void ht_destroy(ht_t *t)
{
    size_t i;
    if (t == NULL) return;
    for (i = 0; i < t->nbuckets; ++i) {
        struct node *node = t->buckets[i];
        while (node != NULL) {
            struct node *next = node->next;
            free(node);
            node = next;
        }
    }
    free(t->buckets);
    free(t);
}

int ht_add(ht_t *t, int key)
{
    size_t bucket;
    struct node *node;
    if (t == NULL) return -1;
    bucket = (size_t)key % t->nbuckets;
    for (node = t->buckets[bucket]; node != NULL; node = node->next) {
        if (node->key == key) {
            ++node->count;
            return 0;
        }
    }
    node = malloc(sizeof *node);
    if (node == NULL) return -1;
    node->key = key;
    node->count = 1;
    node->next = t->buckets[bucket];
    t->buckets[bucket] = node;
    ++t->size;
    return 0;
}

size_t ht_count(const ht_t *t, int key)
{
    const struct node *node;
    if (t == NULL) return 0;
    for (node = t->buckets[(size_t)key % t->nbuckets]; node != NULL; node = node->next)
        if (node->key == key) return node->count;
    return 0;
}

size_t ht_size(const ht_t *t)
{
    return t == NULL ? 0 : t->size;
}

size_t ht_longest_chain(const ht_t *t)
{
    size_t i, longest = 0;
    if (t == NULL) return 0;
    for (i = 0; i < t->nbuckets; ++i) {
        size_t length = 0;
        const struct node *node;
        for (node = t->buckets[i]; node != NULL; node = node->next) ++length;
        if (length > longest) longest = length;
    }
    return longest;
}
