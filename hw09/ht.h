#ifndef HT_H
#define HT_H

#include <stddef.h>

typedef struct ht ht_t; /* opaque */

/* Create an empty table with nbuckets buckets; return NULL for zero or failure. */
ht_t *ht_create(size_t nbuckets);
/* Free the table and all its nodes; NULL is accepted. */
void ht_destroy(ht_t *t);
/* Add one occurrence of a nonnegative key; return 0, or -1 on NULL or allocation failure. */
int ht_add(ht_t *t, int key);
/* Return the count of a nonnegative key, or 0 if absent or t is NULL. */
size_t ht_count(const ht_t *t, int key);
/* Return the number of distinct keys, or 0 if t is NULL. */
size_t ht_size(const ht_t *t);
/* Return the maximum number of nodes in a bucket, or 0 for empty or NULL. */
size_t ht_longest_chain(const ht_t *t);

#endif
