CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude -lm

DAYS   = $(wildcard src/days/day*.c)

COMMON = $(filter-out src/days/%,$(wildcard src/**/*.c src/*.c))

BINS = $(patsubst src/days/%.c,build/%,$(DAYS))

debug: CFLAGS += -g
debug: $(BINS)

release: CFLAGS += -O2
release: $(BINS)

build/%: src/days/%.c $(COMMON)
	@mkdir -p build
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf build