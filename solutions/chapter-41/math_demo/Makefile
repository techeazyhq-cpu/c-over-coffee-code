CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O0
LDLIBS = -lm

root: root.o
	$(CC) $(LDFLAGS) root.o $(LDLIBS) -o $@

root.o: root.c
	$(CC) $(CFLAGS) -c root.c -o root.o

.PHONY: clean
clean:
	rm -f root root.o
