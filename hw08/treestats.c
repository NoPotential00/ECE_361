#include "bst.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    bst_t *t = bst_create();
    if (!t) { fputs("allocation failed\n", stderr); return 2; }
    int key, result;
    while ((result = scanf("%d", &key)) == 1) {
        if (bst_insert(t, key) != 0) {
            fputs("allocation failed\n", stderr);
            bst_destroy(t); return 2;
        }
    }
    int status = 0;
    if (result != EOF) {
        printf("not a number after %zu values\n", bst_size(t));
        status = 1;
    } else if (ferror(stdin)) {
        fputs("input error\n", stderr); status = 2;
    } else if (!bst_size(t)) puts("empty tree");
    else printf("n %zu, height %zu\n", bst_size(t), bst_height(t));
    bst_destroy(t);
    return status;
}
