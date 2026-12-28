CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g -Iinclude -D_GNU_SOURCE

PROGRAMS = main manager reservation cashier worker client
TARGETS = $(addprefix bin/,$(PROGRAMS))

SOURCES = src/main.c src/manager.c src/reservation.c src/cashier.c src/worker.c src/client.c

COMMON = $(filter-out $(SOURCES), $(wildcard src/*.c))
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