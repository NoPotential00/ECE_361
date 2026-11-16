/** @file test_istack.c
 * @brief Behavioral tests for stack ownership, growth, and edge cases.
 */
#include "istack.h"
#include <stdio.h>
#include <stdlib.h>

static int tests = 0, failures = 0;
/** @brief Report a named check and accumulate failures without aborting. */
static void check(int ok, const char *name)
{
    ++tests;
    if (!ok) ++failures;
    printf("%s %s\n", ok ? "PASS" : "FAIL", name);
}

/** @brief Exercise all public operations; return nonzero on any failure. */
int main(void)
{
    istack_t *s = istack_create(), *other = istack_create();
    int value = 77, ok, i;
    size_t n = 99;
    int *copy;
    if (s == NULL || other == NULL) {
        check(0, "create stacks");
        istack_destroy(s);
        istack_destroy(other);
        printf("%d tests, %d failed\n", tests, failures);
        return 1;
    }
    check(istack_is_empty(s) && istack_count(s) == 0 &&
          istack_capacity(s) == ISTACK_START, "initial state");
    check(istack_pop(s, &value) == -1 && value == 77,
          "empty pop preserves output");
    check(istack_peek(s, &value) == -1 && value == 77,
          "empty peek preserves output");
    check(istack_to_array(s, &n) == NULL && n == 0, "empty array");
    ok = 1;
    for (i = 0; i < 8; ++i) if (istack_push(s, i) != 0) ok = 0;
    check(ok && istack_count(s) == 8 && istack_capacity(s) == 8,
          "eight pushes fill initial capacity");
    check(istack_push(s, 8) == 0 && istack_capacity(s) == 16 &&
          istack_count(s) == 9, "ninth push doubles capacity");
    copy = istack_to_array(s, &n);
    ok = copy != NULL && n == 9;
    if (copy != NULL) {
        for (i = 0; i < 9; ++i) if (copy[i] != i) ok = 0;
        copy[8] = -999;
    }
    check(ok, "array is bottom first and growth preserves values");
    check(istack_peek(s, &value) == 0 && value == 8 &&
          istack_count(s) == 9, "array is independent; peek preserves count");
    free(copy);
    ok = 1;
    for (i = 8; i >= 0; --i)
        if (istack_pop(s, &value) != 0 || value != i) ok = 0;
    check(ok && istack_is_empty(s) && istack_capacity(s) == 16,
          "LIFO and capacity never shrinks");
    ok = 1;
    for (i = 0; i < 1000; ++i) if (istack_push(s, i) != 0) ok = 0;
    check(ok && istack_count(s) == 1000 && istack_capacity(s) == 1024,
          "1000 pushes double repeatedly");
    for (i = 999; i >= 0; --i)
        if (istack_pop(s, &value) != 0 || value != i) ok = 0;
    check(ok && istack_is_empty(s), "1000 pops preserve order");
    value = 77;
    check(istack_push(NULL, 1) == -1 && istack_pop(NULL, &value) == -1 &&
          istack_peek(NULL, &value) == -1 && value == 77 &&
          istack_count(NULL) == 0 && istack_capacity(NULL) == 0 &&
          istack_is_empty(NULL), "NULL stack arguments");
    n = 99;
    check(istack_to_array(NULL, &n) == NULL && n == 0 &&
          istack_to_array(NULL, NULL) == NULL, "NULL array arguments");
    check(istack_push(s, -42) == 0 && istack_peek(s, NULL) == 0 &&
          istack_count(s) == 1 && istack_pop(s, NULL) == 0 &&
          istack_pop(s, NULL) == -1 && istack_peek(s, NULL) == -1,
          "NULL value outputs");
    ok = istack_push(s, 12) == 0 && istack_push(other, 34) == 0;
    check(ok && istack_pop(other, &value) == 0 && value == 34 &&
          istack_peek(s, &value) == 0 && value == 12,
          "two stacks are independent");
    copy = istack_to_array(s, NULL);
    check(copy != NULL && copy[0] == 12, "array without count output");
    istack_destroy(s);
    check(copy != NULL && copy[0] == 12, "copy survives nonempty stack destruction");
    free(copy);
    istack_destroy(other);
    istack_destroy(NULL);
    check(1, "destroy empty and NULL stacks");
    printf("%d tests, %d failed\n", tests, failures);
    return failures != 0;
}
