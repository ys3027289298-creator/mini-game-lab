CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: progression

progression: src/progression.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: progression
	./progression

clean:
	rm -f progression
