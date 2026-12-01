CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: gamesave

gamesave: src/gamesave.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: gamesave
	./gamesave

clean:
	rm -f gamesave
