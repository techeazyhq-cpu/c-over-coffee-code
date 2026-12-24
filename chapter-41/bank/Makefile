# Makefile for the bank library, the demo program and the tests.

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude -Isrc -MMD -MP
AR       = ar
ARFLAGS  = rcs

PREFIX   = /usr/local
DESTDIR  =

LIB_SRCS    = $(wildcard src/*.c)
STATIC_OBJS = $(patsubst src/%.c,build/static/%.o,$(LIB_SRCS))
SHARED_OBJS = $(patsubst src/%.c,build/shared/%.o,$(LIB_SRCS))
MAIN_OBJS   = build/main.o
TEST_OBJS   = build/test_bank.o
DEPS        = $(STATIC_OBJS:.o=.d) $(SHARED_OBJS:.o=.d) \
              $(MAIN_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all test clean install
all: cafe_bank cafe_bank_shared

# ---- programs ----

cafe_bank: $(MAIN_OBJS) lib/libbank.a
	$(CC) $(MAIN_OBJS) lib/libbank.a -o $@

cafe_bank_shared: $(MAIN_OBJS) lib/libbank.so
	$(CC) $(MAIN_OBJS) -Llib -lbank -Wl,-rpath,'$$ORIGIN/lib' -o $@

test_bank: $(TEST_OBJS) lib/libbank.a
	$(CC) $(TEST_OBJS) lib/libbank.a -o $@

test: test_bank
	./test_bank

# ---- libraries ----

lib/libbank.a: $(STATIC_OBJS)
	@mkdir -p lib
	rm -f $@
	$(AR) $(ARFLAGS) $@ $^

lib/libbank.so: $(SHARED_OBJS)
	@mkdir -p lib
	$(CC) -shared $^ -o $@

# ---- compiling ----

build/static/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/shared/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fPIC -c $< -o $@

build/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# ---- housekeeping ----

install: all
	install -d $(DESTDIR)$(PREFIX)/include $(DESTDIR)$(PREFIX)/lib
	install -m 644 include/bank.h include/cents.h $(DESTDIR)$(PREFIX)/include
	install -m 644 lib/libbank.a $(DESTDIR)$(PREFIX)/lib
	install -m 755 lib/libbank.so $(DESTDIR)$(PREFIX)/lib

clean:
	rm -rf build lib cafe_bank cafe_bank_shared test_bank

-include $(DEPS)
