/** @file istack.c
 * @brief Heap-backed integer stack implementation.
 */
#include "istack.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/** @brief Private ownership and size information for a stack. */
struct istack {
    int *data;       /**< Owned contiguous storage. */
    size_t count;    /**< Number of initialized values. */
    size_t capacity; /**< Number of allocated slots. */
};

istack_t *istack_create(void)
{
    istack_t *s = malloc(sizeof *s);
    if (s == NULL) return NULL;
    s->data = malloc(ISTACK_START * sizeof *s->data);
    if (s->data == NULL) {
        free(s);
        return NULL;
    }
    s->count = 0;
    s->capacity = ISTACK_START;
    return s;
}

void istack_destroy(istack_t *s)
{
    if (s != NULL) {
        free(s->data);
        free(s);
    }
}

int istack_push(istack_t *s, int v)
{
    if (s == NULL) return -1;
    if (s->count == s->capacity) {
        int *grown;
        size_t capacity;
        if (s->capacity > SIZE_MAX / sizeof *s->data / 2) return -1;
        capacity = s->capacity * 2;
        grown = realloc(s->data, capacity * sizeof *grown);
        if (grown == NULL) return -1;
        s->data = grown;
        s->capacity = capacity;
    }
    s->data[s->count++] = v;
    return 0;
}

int istack_pop(istack_t *s, int *v)
{
    if (s == NULL || s->count == 0) return -1;
    if (v != NULL) *v = s->data[s->count - 1];
    --s->count;
    return 0;
}

int istack_peek(const istack_t *s, int *v)
{
    if (s == NULL || s->count == 0) return -1;
    if (v != NULL) *v = s->data[s->count - 1];
    return 0;
}

size_t istack_count(const istack_t *s) { return s == NULL ? 0 : s->count; }
bool istack_is_empty(const istack_t *s) { return istack_count(s) == 0; }
size_t istack_capacity(const istack_t *s) { return s == NULL ? 0 : s->capacity; }

int *istack_to_array(const istack_t *s, size_t *n)
{
    int *copy;
    if (n != NULL) *n = 0;
    if (istack_is_empty(s)) return NULL;
    copy = malloc(s->count * sizeof *copy);
    if (copy == NULL) return NULL;
    memcpy(copy, s->data, s->count * sizeof *copy);
    if (n != NULL) *n = s->count;
    return copy;
}
