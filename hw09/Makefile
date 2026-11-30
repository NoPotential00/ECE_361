CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g

.PHONY: all test memcheck clean
all: tests/test_ht

tests/test_ht: tests/test_ht.c ht.c ht.h
	$(CC) $(CFLAGS) -I. tests/test_ht.c ht.c -o $@

test: tests/test_ht
	./tests/test_ht

memcheck:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer" test

clean:
	rm -f tests/test_ht
