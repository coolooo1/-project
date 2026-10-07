CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
PYTHON = python3
TARGET = build/student_manager

.PHONY: all test clean

all: $(TARGET)

$(TARGET): src/student_manager.c
	mkdir -p build
	$(CC) $(CFLAGS) $< -o $@

test: $(TARGET)
	$(PYTHON) tests/test_cli.py

clean:
	rm -rf build
