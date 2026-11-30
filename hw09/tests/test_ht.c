#include "ht.h"
#include <stdio.h>

static int failures;

static void check(int ok, const char *name)
{
    printf("%s: %s\n", ok ? "PASS" : "FAIL", name);
    if (!ok) ++failures;
}

static void chain_case(size_t buckets, int step, size_t expected, const char *name)
{
    ht_t *t = ht_create(buckets);
    int i, ok = t != NULL;
    if (t != NULL) {
        for (i = 1; i <= 1000; ++i)
            if (ht_add(t, i * step) != 0) ok = 0;
        for (i = 1; i <= 1000; ++i)
            if (ht_count(t, i * step) != 1) ok = 0;
        if (ht_size(t) != 1000 || ht_longest_chain(t) != expected) ok = 0;
    }
    check(ok, name);
    ht_destroy(t);
}

int main(void)
{
    ht_t *t;
    int ok;
    check(ht_create(0) == NULL, "zero buckets");
    ht_destroy(NULL);
    check(ht_add(NULL, 5) == -1 && ht_count(NULL, 5) == 0 &&
          ht_size(NULL) == 0 && ht_longest_chain(NULL) == 0, "NULL arguments");
    t = ht_create(10);
    check(t != NULL, "create table");
    if (t != NULL) {
        check(ht_size(t) == 0 && ht_count(t, 5) == 0 &&
              ht_longest_chain(t) == 0, "empty table");
        ok = ht_add(t, 5) == 0 && ht_add(t, 5) == 0 && ht_add(t, 5) == 0;
        check(ok && ht_count(t, 5) == 3 && ht_size(t) == 1 &&
              ht_longest_chain(t) == 1, "repeated key");
        ok = ht_add(t, 15) == 0;
        check(ok && ht_count(t, 5) == 3 && ht_count(t, 15) == 1 &&
              ht_count(t, 25) == 0 && ht_size(t) == 2 &&
              ht_longest_chain(t) == 2, "collision and missing key");
        ht_destroy(t);
    }
    chain_case(10, 1, 100, "1..1000, 10 buckets");
    chain_case(1000, 1, 1, "1..1000, 1000 buckets");
    chain_case(1000, 10, 10, "multiples of 10, 1000 buckets");
    chain_case(1009, 10, 1, "multiples of 10, 1009 buckets");
    return failures ? 1 : 0;
}
