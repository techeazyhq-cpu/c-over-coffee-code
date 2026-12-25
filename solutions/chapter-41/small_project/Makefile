CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -Wpedantic
CPPFLAGS = -MMD -MP

OBJS = main.o util.o

# The first rule is the default goal, so "make" runs "all".
.PHONY: all clean
all: shop

shop: $(OBJS)
	$(CC) $(OBJS) -o $@

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(OBJS:.o=.d) shop

-include $(OBJS:.o=.d)
