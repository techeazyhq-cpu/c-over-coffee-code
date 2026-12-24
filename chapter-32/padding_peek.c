#include <stddef.h>
#include <stdio.h>

/* A peek at Chapter 33: a struct is one box that holds several named
   fields in a fixed order. Read the fields as "name inside the box". */
struct order_loose {
    char size_code;     /* 1 byte  */
    int cup_count;      /* 4 bytes */
    char is_paid;       /* 1 byte  */
    double price;       /* 8 bytes */
};

struct order_tight {
    double price;
    int cup_count;
    char size_code;
    char is_paid;
};

int main(void)
{
    printf("order_loose: size %zu\n", sizeof(struct order_loose));
    printf("  size_code at %zu\n", offsetof(struct order_loose, size_code));
    printf("  cup_count at %zu\n", offsetof(struct order_loose, cup_count));
    printf("  is_paid   at %zu\n", offsetof(struct order_loose, is_paid));
    printf("  price     at %zu\n", offsetof(struct order_loose, price));

    printf("order_tight: size %zu\n", sizeof(struct order_tight));
    printf("  price     at %zu\n", offsetof(struct order_tight, price));
    printf("  cup_count at %zu\n", offsetof(struct order_tight, cup_count));
    printf("  size_code at %zu\n", offsetof(struct order_tight, size_code));
    printf("  is_paid   at %zu\n", offsetof(struct order_tight, is_paid));
    return 0;
}
