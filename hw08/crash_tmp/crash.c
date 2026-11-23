#include "bst.h"
int main(void) { bst_t *t = bst_create(); size_t visits; bst_contains(t, 1, &visits); bst_destroy(t); return 0; }
