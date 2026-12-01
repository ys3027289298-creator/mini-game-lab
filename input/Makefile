CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: input

input: src/input.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: input
	./input

clean:
	rm -f input
