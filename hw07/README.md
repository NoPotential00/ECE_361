# Homework 7: growing stack and bracket checker

## Build and run

Requires a C11 compiler and GNU Make. Run commands from this directory.

Linux (GCC):

```sh
make
./balance < inputs/balanced.txt
make test
make memcheck
make clean
```

The regression script checks exact output and exit status. Lines and columns
count from 1, and each newline starts a new line. Every bracket counts, even
inside comments and quoted text. Processing stops at the first bracket error.

Direct compiler commands also work:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic balance.c istack.c -o balance
gcc -std=c11 -Wall -Wextra -Wpedantic -I. tests/test_istack.c istack.c -o tests/test_istack
```

## Tests and memory checks

`make test` runs 18 stack checks and nine regression inputs: balanced, depth 20,
empty, mismatched closer, unexpected closer, unclosed openers, multiline location,
brackets in strings/comments, and stopping at the first error. Each expected
output is paired with a `.status` exit code. The tests cover growth, copy
ownership, LIFO, NULL arguments, independent stacks, and destruction.

`make memcheck` cleans, rebuilds both executables with AddressSanitizer and
UndefinedBehaviorSanitizer, then runs both suites. Leak detection is enabled on
Linux only. On macOS, run `leaks --atExit -- ./tests/test_istack` for
leaks after a normal build. Run `make clean` before changing compiler flags.

The stack starts with eight slots, doubles when full, and never shrinks. Failed
allocation or size overflow leaves an existing stack unchanged. Array copies
belong to the caller and remain valid after the stack is destroyed. A NULL count
output for `istack_to_array` is supported. Dangling stack pointers are never valid.
Allocation and stdin read failures produce a diagnostic on stderr and status 2;
bracket errors use status 1 and balanced input uses status 0.

## Doxygen

Public API contracts and private helpers have Doxygen comments. If Doxygen is
installed, generate HTML with:

```sh
doxygen -g Doxyfile
```

Set `INPUT = istack.h istack.c balance.h balance.c tests/test_istack.c`,
`EXTRACT_ALL = YES`, and `GENERATE_LATEX = NO` in the generated configuration,
then run `doxygen Doxyfile`.

## Deliberate memory bugs (Part 4)

Results are recorded below after running isolated temporary copies. The submitted
sources retain all destruction calls and never intentionally reuse freed stacks.

Experiments were run on Ubuntu WSL with GCC 15.2 using `make memcheck` in
three separate temporary copies. These are the first error lines (the separator
line is omitted); process IDs and addresses vary between runs.

1. **Destroy the same stack twice:** inserted a second `istack_destroy(s)`
   immediately after destruction in the unit test.

   ```text
   ==447==ERROR: AddressSanitizer: heap-use-after-free on address 0x77e675ce0040 at pc 0x58da99a35387 bp 0x7fff7b4a56d0 sp 0x7fff7b4a56c0
   ```

   The second destroy reads the freed stack structure to get its array pointer,
   so ASan catches a use-after-free before a second free can occur.

2. **Push after destruction:** inserted `istack_push(s, 123)` immediately after
   destruction in the unit test.

   ```text
   ==469==ERROR: AddressSanitizer: heap-use-after-free on address 0x6d8216ee0048 at pc 0x55a4049d04ee bp 0x7ffde7ba7610 sp 0x7ffde7ba7600
   ```

   Push reads count/capacity from an already freed stack structure.

3. **Omit destruction in the checker:** removed the cleanup call in a temporary
   copy of `balance.c` and ran `make memcheck`.

   ```text
   ==498==ERROR: LeakSanitizer: detected memory leaks
   ```

   The stack structure and its backing array remain allocated when the process
   exits, producing direct and indirect leaks.

All deliberate bugs exist only in temporary copies. The final implementation
passes all 18 unit checks and nine regressions in the normal and sanitized
Linux suites with no reports.
