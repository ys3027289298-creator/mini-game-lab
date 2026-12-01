CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: camerarig

camerarig: src/camerarig.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: camerarig
	./camerarig

clean:
	rm -f camerarig
