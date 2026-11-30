#include "store.h"
#include <stdlib.h>
typedef struct node { record_t record; struct node *left, *right; } node_t;
struct store { node_t *root; size_t count; };
int record_compare(const record_t *a, const record_t *b) {
    if (a->state != b->state) return a->state < b->state ? -1 : 1;
    if (a->reading.timestamp != b->reading.timestamp) return a->reading.timestamp < b->reading.timestamp ? -1 : 1;
    return 0;
}
store_t *store_create(void) { return calloc(1, sizeof(store_t)); }
int store_insert(store_t *s, const record_t *r) {
    if (!s || !r) return -1;
    node_t **p = &s->root;
    while (*p) { int c = record_compare(r, &(*p)->record); if (!c) return 1; p = c < 0 ? &(*p)->left : &(*p)->right; }
    node_t *n = malloc(sizeof(*n)); if (!n) return -1;
    *n = (node_t){.record = *r}; *p = n; s->count++; return 0;
}
int store_find(const store_t *s, state_t state, time_t timestamp, record_t *out) {
    if (!s || !out) return -1;
    record_t key = {.state = state, .reading.timestamp = timestamp};
    node_t *n = s->root;
    while (n) { int c = record_compare(&key, &n->record); if (!c) { *out = n->record; return 0; } n = c < 0 ? n->left : n->right; }
    return 1;
}
static void walk(node_t *n, store_visit_fn fn, void *ctx) { if (n) { walk(n->left, fn, ctx); fn(&n->record, ctx); walk(n->right, fn, ctx); } }
void store_walk(const store_t *s, store_visit_fn fn, void *ctx) { if (s && fn) walk(s->root, fn, ctx); }
size_t store_count(const store_t *s) { return s ? s->count : 0; }
static size_t height(node_t *n) { if (!n) return 0; size_t a = height(n->left), b = height(n->right); return 1 + (a > b ? a : b); }
size_t store_height(const store_t *s) { return s ? height(s->root) : 0; }
static void destroy(node_t *n) { if (n) { destroy(n->left); destroy(n->right); free(n); } }
void store_destroy(store_t *s) { if (s) { destroy(s->root); free(s); } }
