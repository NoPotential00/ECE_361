CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic
LDLIBS = -lm
EXEEXT =
ifeq ($(OS),Windows_NT)
SHELL = cmd.exe
.SHELLFLAGS = /c
EXEEXT = .exe
RUN_TEST = tests\test_hw06.exe
REGRESS = powershell.exe -NoProfile -ExecutionPolicy Bypass -File regress.ps1
else
SHELL = /bin/sh
RUN_TEST = ./tests/test_hw06
REGRESS = sh regress.sh
endif
OBJECTS = sensor.o panel.o scenario.o iom361_r4.o
.PHONY: all test clean
all: replay$(EXEEXT)
replay$(EXEEXT): main.o $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@
tests/test_hw06$(EXEEXT): tests/test_hw06.o $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@
main.o: main.c sensor.h panel.h scenario.h iom361_r4.h
sensor.o: sensor.c sensor.h iom361_r4.h
panel.o: panel.c panel.h iom361_r4.h
scenario.o: scenario.c scenario.h
iom361_r4.o: iom361_r4.c iom361_r4.h
tests/test_hw06.o: tests/test_hw06.c sensor.h panel.h scenario.h iom361_r4.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -I. -c $< -o $@
test: replay$(EXEEXT) tests/test_hw06$(EXEEXT)
	$(RUN_TEST)
	$(REGRESS)
clean:
ifeq ($(OS),Windows_NT)
	powershell.exe -NoProfile -Command "Remove-Item -Path '*.o','tests/*.o','replay','replay.exe','tests/test_hw06','tests/test_hw06.exe' -Force -ErrorAction SilentlyContinue; exit 0"
else
	rm -f *.o tests/*.o replay replay.exe tests/test_hw06 tests/test_hw06.exe
endif
