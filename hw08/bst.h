#ifndef BST_H
#define BST_H
#include <stdbool.h>
#include <stddef.h>

typedef struct bst bst_t; /* opaque */
/** Create an empty tree, or return NULL if allocation fails. */
bst_t *bst_create(void);
/** Free a tree and all its nodes. NULL is allowed. */
void bst_destroy(bst_t *t);
/** Insert key (duplicates go right); return 0, or -1 for NULL or allocation failure. */
int bst_insert(bst_t *t, int key);
/** Remove the first matching key; return 0, or -1 if t is NULL or key is absent. */
int bst_remove(bst_t *t, int key);
/** Search t for key; optionally store the number of nodes compared in visits.
 * NULL t is empty. Returns true if found. */
bool bst_contains(const bst_t *t, int key, size_t *visits);
/** Return the number of keys in t; NULL gives zero. */
size_t bst_size(const bst_t *t);
/** Return the longest root-to-leaf path in nodes; NULL gives zero. */
size_t bst_height(const bst_t *t);
#endif
