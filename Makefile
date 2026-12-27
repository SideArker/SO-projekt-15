CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g -Iinclude -D_GNU_SOURCE

PROGRAMS = main manager reservation cashier worker client
TARGETS = $(addprefix bin/,$(PROGRAMS))

COMMON = $(wildcard src/config.c src/shared_memory.c src/semaphores.c src/message_queue.c src/fleet.c src/billing.c src/logger.c src/utils.c)
HEADERS = $(wildcard include/*.h)

.PHONY: all run clean

all: $(TARGETS)

bin/%: src/%.c $(COMMON) $(HEADERS) | bin
	$(CC) $(CFLAGS) $< $(COMMON) -o $@

bin logs:
	mkdir -p $@

run: all | logs
	./bin/main $(ARGS)

clean:
	rm -rf bin