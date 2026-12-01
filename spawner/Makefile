CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: spawner

spawner: src/spawner.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: spawner
	./spawner

clean:
	rm -f spawner
