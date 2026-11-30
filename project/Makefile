CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
LDLIBS = -lm
SOURCES = main.c sensor.c fsm.c store.c aux.c report.c status.c bits.c iom361_r4.c
OBJECTS = $(SOURCES:.c=.o)
DEPS = $(OBJECTS:.o=.d)
TESTS = tests/test_store tests/test_modules
.PHONY: all test clean
all: kiln
kiln: $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS) $(LDLIBS)
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@
-include $(DEPS)
tests/test_store: tests/test_store.c store.c store.h sensor.h fsm.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -I. $(LDFLAGS) -o $@ tests/test_store.c store.c $(LDLIBS)
tests/test_modules: tests/test_modules.c aux.c fsm.c sensor.c iom361_r4.c report.c store.c status.c bits.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -I. $(LDFLAGS) -o $@ $^ $(LDLIBS)
test: kiln $(TESTS)
	@passed=0; failed=0; for test in $(TESTS) tests/run_scenarios.sh; do if ./$$test; then passed=$$((passed+1)); else failed=$$((failed+1)); fi; done; echo "$$passed test suites passed, $$failed failed"; test $$failed -eq 0
clean:
	$(RM) kiln $(OBJECTS) $(DEPS) $(TESTS)
