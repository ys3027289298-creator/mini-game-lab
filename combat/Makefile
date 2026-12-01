CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: combat

combat: src/combat.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: combat
	./combat

clean:
	rm -f combat
