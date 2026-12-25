#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>

struct order_loose {
    char size_code;
    double price;
    short table_number;
    char is_paid;
    int cup_count;
    long order_id;
};

struct order_sorted {
    long order_id;
    double price;
    int cup_count;
    short table_number;
    char size_code;
    char is_paid;
};

int main(void)
{
    printf("order_loose : size %zu, alignment %zu, multiple: %s\n",
           sizeof(struct order_loose), alignof(struct order_loose),
           sizeof(struct order_loose) % alignof(struct order_loose) == 0
               ? "yes" : "NO");
    printf("  size_code %zu, price %zu, table_number %zu, is_paid %zu, "
           "cup_count %zu, order_id %zu\n",
           offsetof(struct order_loose, size_code),
           offsetof(struct order_loose, price),
           offsetof(struct order_loose, table_number),
           offsetof(struct order_loose, is_paid),
           offsetof(struct order_loose, cup_count),
           offsetof(struct order_loose, order_id));
    printf("order_sorted: size %zu, alignment %zu, multiple: %s\n",
           sizeof(struct order_sorted), alignof(struct order_sorted),
           sizeof(struct order_sorted) % alignof(struct order_sorted) == 0
               ? "yes" : "NO");
    printf("  order_id %zu, price %zu, cup_count %zu, table_number %zu, "
           "size_code %zu, is_paid %zu\n",
           offsetof(struct order_sorted, order_id),
           offsetof(struct order_sorted, price),
           offsetof(struct order_sorted, cup_count),
           offsetof(struct order_sorted, table_number),
           offsetof(struct order_sorted, size_code),
           offsetof(struct order_sorted, is_paid));
    printf("saving: %zu bytes\n",
           sizeof(struct order_loose) - sizeof(struct order_sorted));
    return 0;
}
