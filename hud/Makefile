CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: hud

hud: src/hud.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: hud
	./hud

clean:
	rm -f hud
