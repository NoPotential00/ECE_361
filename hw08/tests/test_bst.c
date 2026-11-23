#include "bst.h"
#include <stdio.h>
static int failures;
#define CHECK(name, expression) do { \
    int ok = !!(expression); printf("%s %s\n", ok ? "PASS" : "FAIL", name); \
    failures += !ok; \
} while (0)
int main(void) {
    size_t visits = 99;
    bst_t *t = bst_create();
    if (!t) return 1;
    CHECK("empty search", !bst_contains(t, 1, &visits) && visits == 0);
    visits = 99;
    CHECK("null tree", !bst_contains(NULL, 1, &visits) && visits == 0 &&
          bst_size(NULL) == 0 && bst_height(NULL) == 0 && bst_insert(NULL, 1) == -1);
    const int values[] = {27, 14, 35, 10, 19, 31, 42};
    int inserted = 1;
    for (size_t i = 0; i < 7; ++i) inserted &= bst_insert(t, values[i]) == 0;
    CHECK("original size and height", inserted && bst_size(t) == 7 && bst_height(t) == 3);
    CHECK("found with visits", bst_contains(t, 31, &visits) && visits == 3);
    CHECK("missing with visits", !bst_contains(t, 15, &visits) && visits == 3);
    CHECK("optional visits", bst_contains(t, 27, NULL));
    bst_destroy(t);
    bst_destroy(NULL);
    t = bst_create(); if (!t) return 1;
    CHECK("duplicate retained", bst_insert(t, 5) == 0 && bst_insert(t, 5) == 0 &&
          bst_size(t) == 2 && bst_height(t) == 2);
    bst_destroy(t);
    t = bst_create(); if (!t) return 1;
    inserted = 1;
    for (int i = 0; i < 100; ++i) inserted &= bst_insert(t, i) == 0;
    CHECK("increasing order", inserted && bst_size(t) == 100 && bst_height(t) == 100);
    bst_destroy(t);
    return failures ? 1 : 0;
}
