CC       = gcc
CFLAGS   = -std=c11 -g -Wall -Wextra -Wpedantic
SANITIZE = -fsanitize=address,undefined
WRAPS    = -Wl,--wrap=malloc,--wrap=realloc

LIB_SRCS = menu.c money.c status.c read_int.c
OOM_SRCS = test_menu_oom.c fault.c $(LIB_SRCS)

.PHONY: all test oom clean
all: menu_tool

menu_tool: menu_main.c $(LIB_SRCS)
	$(CC) $(CFLAGS) $(SANITIZE) -o $@ $^

test: test_ext test_invalid_files test_load_all
	./test_ext
	./test_invalid_files
	./test_load_all

test_ext: test_ext.c $(LIB_SRCS)
	$(CC) $(CFLAGS) $(SANITIZE) -o $@ $^

test_invalid_files: test_invalid_files.c $(LIB_SRCS)
	$(CC) $(CFLAGS) $(SANITIZE) -o $@ $^

test_load_all: test_load_all.c $(LIB_SRCS)
	$(CC) $(CFLAGS) $(SANITIZE) -o $@ $^

# Fail every allocation point once, then from each point onward,
# under the sanitizers (flags at compile AND link time).
oom: test_menu_oom
	./test_menu_oom big_menu.txt
	./test_menu_oom big_menu.txt --from-n-onward

test_menu_oom: $(OOM_SRCS)
	$(CC) $(CFLAGS) $(SANITIZE) $(WRAPS) -o $@ $^

clean:
	rm -f menu_tool test_ext test_invalid_files test_load_all test_menu_oom \
	    sticky_demo saved_menu.txt saved_menu.txt.tmp many_bad.txt
