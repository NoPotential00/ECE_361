CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
ifeq ($(OS),Windows_NT)
TARGET = pie.exe
CLEAN = if exist pie.exe del /Q pie.exe
else
TARGET = pie
CLEAN = rm -f pie
endif

.PHONY: all clean

all: $(TARGET)

$(TARGET): pie.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	$(CLEAN)
