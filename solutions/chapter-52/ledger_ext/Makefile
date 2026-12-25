# The Cafe Ledger (extended): build with `make`, test with `make test`.
CC       := gcc
CPPFLAGS := -Isrc -MMD -MP
CFLAGS   := -std=c11 -Wall -Wextra -Wpedantic -g -O2
SANFLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer -O1
PREFIX   ?= /usr/local
VERSION  := 1.1

SOURCES  := $(wildcard src/*.c)
OBJECTS  := $(SOURCES:src/%.c=build/%.o)
LIBOBJECTS := $(filter-out build/main.o,$(OBJECTS))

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

# A unit test that links every module except main.c.
test_overflow: tests/test_overflow.c $(LIBOBJECTS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $^

test: cafe_ledger test_overflow
	sh tests/run_tests.sh ./cafe_ledger
	./test_overflow data/menu.txt

test-san: cafe_ledger_san
	sh tests/run_tests.sh ./cafe_ledger_san

# make install PREFIX=/some/folder   (default /usr/local; DESTDIR is honoured)
install: cafe_ledger
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 755 cafe_ledger $(DESTDIR)$(PREFIX)/bin/cafe_ledger

# make dist: a .tar.gz with the sources, the data, the tests and the Makefile
dist:
	mkdir -p cafe_ledger-$(VERSION)
	cp -r Makefile src data tests cafe_ledger-$(VERSION)/
	tar -czf cafe_ledger-$(VERSION).tar.gz cafe_ledger-$(VERSION)
	rm -r cafe_ledger-$(VERSION)

clean:
	rm -rf build cafe_ledger cafe_ledger_san test_overflow cafe_ledger-$(VERSION) cafe_ledger-$(VERSION).tar.gz

.PHONY: all test test-san install dist clean

-include $(OBJECTS:.o=.d)
