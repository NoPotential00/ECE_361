#include "bst.h"
#include <stdio.h>

static int failures;
#define CHECK(name, expr) do { int ok = !!(expr); \
    printf("%s %s\n", ok ? "PASS" : "FAIL", name); failures += !ok; } while (0)

int main(void) {
    bst_t *t = bst_create();
    if (!t) return 1;
    CHECK("null and missing", bst_remove(NULL, 1) == -1 && bst_remove(t, 1) == -1);
    const int keys[] = {27, 14, 35, 10, 19, 31, 42};
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; ++i)
        if (bst_insert(t, keys[i])) { bst_destroy(t); return 1; }
    CHECK("remove leaf", bst_remove(t, 10) == 0 && !bst_contains(t, 10, NULL) && bst_size(t) == 6);
    CHECK("remove one child", bst_remove(t, 14) == 0 && bst_contains(t, 19, NULL) && bst_size(t) == 5);
    CHECK("remove two children", bst_remove(t, 27) == 0 && !bst_contains(t, 27, NULL) && bst_contains(t, 31, NULL) && bst_size(t) == 4);
    size_t visits = 0;
    CHECK("successor becomes root", bst_contains(t, 31, &visits) && visits == 1);
    CHECK("missing leaves tree unchanged", bst_remove(t, 99) == -1 && bst_size(t) == 4);
    bst_destroy(t);
    t = bst_create(); if (!t) return 1;
    CHECK("duplicates inserted", bst_insert(t, 5) == 0 && bst_insert(t, 5) == 0);
    CHECK("remove one duplicate", bst_remove(t, 5) == 0 && bst_size(t) == 1 && bst_contains(t, 5, NULL));
    CHECK("remove last root", bst_remove(t, 5) == 0 && bst_size(t) == 0 && !bst_contains(t, 5, NULL));
    bst_destroy(t);
    return failures ? 1 : 0;
}
