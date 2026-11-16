/** @file balance.c
 * @brief Check all brackets from stdin, including those in comments/strings.
 */
#include "balance.h"
#include "istack.h"
#include <stdio.h>

/** @brief Return the closing bracket corresponding to a known opener. */
static int closing(int opener)
{
    return opener == '(' ? ')' : opener == '[' ? ']' : '}';
}

int main(void)
{
    istack_t *s = istack_create();
    size_t line = 1, column = 0, pairs = 0, deepest = 0;
    int ch, top, result = 2;
    if (s == NULL) {
        fputs("error: out of memory\n", stderr);
        return result;
    }
    while ((ch = getchar()) != EOF) {
        ++column;
        if (ch == '(' || ch == '[' || ch == '{') {
            if (istack_push(s, ch) != 0) {
                fputs("error: out of memory\n", stderr);
                goto done;
            }
            if (istack_count(s) > deepest) deepest = istack_count(s);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            result = 1;
            if (istack_pop(s, &top) != 0) {
                printf("line %zu, column %zu: found '%c', nothing open\n",
                       line, column, ch);
                goto done;
            }
            if (closing(top) != ch) {
                printf("line %zu, column %zu: found '%c', expected '%c'\n",
                       line, column, ch, closing(top));
                goto done;
            }
            ++pairs;
        }
        if (ch == '\n') { ++line; column = 0; }
    }
    if (ferror(stdin)) {
        fputs("error: could not read standard input\n", stderr);
        result = 2;
    } else if (istack_peek(s, &top) == 0) {
        printf("end of input: %zu still open, innermost '%c'\n",
               istack_count(s), top);
        result = 1;
    } else {
        printf("balanced: %zu pairs, deepest %zu\n", pairs, deepest);
        result = 0;
    }
done:
    istack_destroy(s);
    return result;
}
