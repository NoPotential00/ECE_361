#include "report.h"
#include <stdlib.h>
typedef struct { record_t *records; size_t count; } collector_t;
static void collect(const record_t *r, void *ctx) { collector_t *c = ctx; c->records[c->count++] = *r; }
static int by_time(const void *a, const void *b) {
    const record_t *x = a, *y = b;
    return (x->reading.timestamp > y->reading.timestamp) - (x->reading.timestamp < y->reading.timestamp);
}
int report_print(const store_t *s, FILE *out) {
    if (!s || !out) return -1;
    size_t n = store_count(s); collector_t c = {0};
    if (n) { c.records = malloc(n * sizeof(*c.records)); if (!c.records) return -1; store_walk(s, collect, &c); qsort(c.records, n, sizeof(*c.records), by_time); }
    double ticks[STATE_COUNT] = {0}, total = 0;
    for (size_t i = 0; i + 1 < n; i++) {
        double d = difftime(c.records[i+1].reading.timestamp, c.records[i].reading.timestamp);
        if (c.records[i].state >= IDLE && c.records[i].state < STATE_COUNT && d > 0) { ticks[c.records[i].state] += d; total += d; }
    }
    for (int i = 0; i < STATE_COUNT; i++) fprintf(out, "%s: %.0f ticks (%.1f%%)\n", state_name((state_t)i), ticks[i], total ? ticks[i] * 100 / total : 0.0);
    free(c.records); return ferror(out) ? -1 : 0;
}
