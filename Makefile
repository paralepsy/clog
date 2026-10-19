CFLAGS = -std=c99 -Wall -Wextra -Wpedantic
SRC = $(wildcard *.c *.h)

all: format test

test: test.c
	clang $(CFLAGS) test.c -o test

format:
	clang-format -i $(SRC)

clean:
	rm -rf test test.txt compile_commands.json

.PHONY: all format clean
