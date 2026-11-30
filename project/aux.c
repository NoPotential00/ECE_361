#include "aux.h"
#include <stdlib.h>
struct aux { event_t data[4]; size_t head, count, dropped; };
aux_t *aux_create(void) { return calloc(1, sizeof(aux_t)); }
int aux_enqueue(aux_t *q, event_t event) {
    if (!q) return -1;
    if (q->count == 4) { q->dropped++; return 1; }
    q->data[(q->head + q->count) % 4] = event; q->count++; return 0;
}
int aux_dequeue(aux_t *q, event_t *event) {
    if (!q || !event) return -1;
    if (!q->count) return 1;
    *event = q->data[q->head]; q->head = (q->head + 1) % 4; q->count--; return 0;
}
int aux_peek(const aux_t *q, event_t *event) {
    if (!q || !event) return -1;
    if (!q->count) return 1;
    *event = q->data[q->head]; return 0;
}
size_t aux_count(const aux_t *q) { return q ? q->count : 0; }
size_t aux_dropped(const aux_t *q) { return q ? q->dropped : 0; }
int aux_is_empty(const aux_t *q) { return aux_count(q) == 0; }
int aux_is_full(const aux_t *q) { return aux_count(q) == 4; }
void aux_destroy(aux_t *q) { free(q); }
