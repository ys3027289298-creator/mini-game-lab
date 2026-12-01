CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: debug

debug: src/debug.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: debug
	./debug

clean:
	rm -f debug
