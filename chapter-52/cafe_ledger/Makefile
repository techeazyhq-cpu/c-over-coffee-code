# The Cafe Ledger: build with `make`, test with `make test`.
CC       := gcc
CPPFLAGS := -Isrc -MMD -MP
CFLAGS   := -std=c11 -Wall -Wextra -Wpedantic -g -O2
SANFLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer -O1

SOURCES  := $(wildcard src/*.c)
OBJECTS  := $(SOURCES:src/%.c=build/%.o)

all: cafe_ledger

cafe_ledger: $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

build:
	mkdir -p build

# The same program, built with the sanitizers switched on.
cafe_ledger_san: $(SOURCES)
	$(CC) -std=c11 -Wall -Wextra -g $(SANFLAGS) -Isrc -o $@ $^

test: cafe_ledger
	sh tests/run_tests.sh ./cafe_ledger

test-san: cafe_ledger_san
	sh tests/run_tests.sh ./cafe_ledger_san

clean:
	rm -rf build cafe_ledger cafe_ledger_san

.PHONY: all test test-san clean

-include $(OBJECTS:.o=.d)
