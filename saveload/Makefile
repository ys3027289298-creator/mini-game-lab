CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: saveload

saveload: src/saveload.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: saveload
	./saveload

clean:
	rm -f saveload
