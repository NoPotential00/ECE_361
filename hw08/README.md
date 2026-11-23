# Homework 8: Binary search tree

Run `make` to build `treestats`, `make test` for the unit and command-line tests, `make memcheck` to run them with AddressSanitizer and UndefinedBehaviorSanitizer, `make bonus` for the sanitized removal tests, and `make clean` to remove built programs. The sanitizer targets require a compiler and runtime with both sanitizers installed.

## Original search crash

The triggering test creates an empty tree and searches it for 1. The original search evaluates `current->data` in the loop condition when `current` is NULL, so it dereferences a null pointer. Its original main never noticed because it always inserted seven nodes before searching; a missing key in that nonempty tree is checked after following a child pointer.

The faithful pre-fix port and its triggering driver are in `crash_tmp/bst.c` and `crash_tmp/crash.c`. Compiling and running that driver in Ubuntu with the same sanitizer flags as `make memcheck` produced this first diagnostic line:

```text
crash_tmp/bst.c:55:19: runtime error: member access within null pointer of type 'const struct node'
```

## Insertion order experiment

For integers 1 through 1023, the increasing-order run produced:

```text
n 1023, height 1023
```

The run using `seq 1 1023 | sort -R | ./treestats` produced:

```text
n 1023, height 24
```

Increasing insertion order makes this unbalanced tree a chain, while shuffled insertion can produce a much shorter tree (the exact height varies with the shuffle). A search can visit as many nodes as the tree's height, so the chain can require 1023 visits while this shuffled tree requires at most 24.
