CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Wno-gnu-zero-variadic-macro-arguments
SRC = $(wildcard *.c *.h)

all: format test

test: $(SRC)
	clang $(CFLAGS) test.c -o test

format:
	clang-format -i $(SRC)

clean:
	rm -rf test test.txt compile_commands.json

.PHONY: all format clean
