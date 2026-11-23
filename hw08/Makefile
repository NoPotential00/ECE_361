CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
.PHONY: all test memcheck bonus clean
all: treestats

treestats: treestats.c bst.c bst.h
	$(CC) $(CFLAGS) treestats.c bst.c -o $@

tests/test_bst: tests/test_bst.c bst.c bst.h
	$(CC) $(CFLAGS) -I. tests/test_bst.c bst.c -o $@

test: treestats tests/test_bst
	./tests/test_bst
	sh ./regress.sh

memcheck:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer" test

bonus:
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer -I. tests/test_remove.c bst.c -o tests/test_remove
	./tests/test_remove

clean:
	rm -f treestats treestats.exe tests/test_bst tests/test_bst.exe tests/test_remove tests/test_remove.exe
