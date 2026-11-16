CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
SHELL = /bin/sh

.PHONY: all test memcheck clean
all: balance
balance: balance.c balance.h istack.c istack.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) balance.c istack.c $(LDLIBS) -o $@
tests/test_istack: tests/test_istack.c istack.c istack.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -I. $(LDFLAGS) tests/test_istack.c istack.c $(LDLIBS) -o $@
test: all tests/test_istack
	./tests/test_istack
	sh regress.sh
memcheck:
	$(MAKE) clean
	ASAN_OPTIONS=detect_leaks=$(if $(filter Linux,$(shell uname -s)),1,0) $(MAKE) CFLAGS="$(CFLAGS) -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined" test
clean:
	rm -f balance tests/test_istack
