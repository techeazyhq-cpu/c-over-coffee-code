#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ORDER_COUNT 8
#define SPARE_INDEX 5

/* Every function below hides one bug on purpose. */

static void leak_orders(void)
{
    int *const orders = malloc(ORDER_COUNT * sizeof *orders);

    if (orders == NULL) {
        return;
    }
    for (int index = 0; index < ORDER_COUNT; index++) {
        orders[index] = (index + 1) * 10;
    }
    printf("first order: %d\n", orders[0]);
    /* The unit is never given back. */
}

static void release(int *const orders)
{
    free(orders);
}

static void double_release(void)
{
    int *const orders = malloc(ORDER_COUNT * sizeof *orders);

    if (orders == NULL) {
        return;
    }
    orders[0] = 10;
    release(orders);
    release(orders); /* the same key, returned twice */
}

static void read_after_release(void)
{
    int *const orders = malloc(ORDER_COUNT * sizeof *orders);

    if (orders == NULL) {
        return;
    }
    for (int index = 0; index < ORDER_COUNT; index++) {
        orders[index] = (index + 1) * 10;
    }
    release(orders);
    printf("spare order: %d\n", orders[SPARE_INDEX]); /* moved back in */
}

static void write_past_the_end(void)
{
    int *const orders = malloc(ORDER_COUNT * sizeof *orders);

    if (orders == NULL) {
        return;
    }
    for (int index = 0; index <= ORDER_COUNT; index++) { /* <= is the bug */
        orders[index] = (index + 1) * 10;
    }
    printf("last order: %d\n", orders[ORDER_COUNT - 1]);
    free(orders);
}

static void read_unwritten(void)
{
    int *const orders = malloc(ORDER_COUNT * sizeof *orders);

    if (orders == NULL) {
        return;
    }
    orders[0] = 10; /* slots 1 to 7 are never written */
    if (orders[2] > 0) {
        printf("slot 2 has an order\n");
    } else {
        printf("slot 2 is empty\n");
    }
    free(orders);
}

static void print_usage(const char *const program)
{
    fprintf(stderr, "usage: %s leak|double|after|past|unwritten\n", program);
}

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        print_usage(argv[0]);
        return 1;
    }
    if (strcmp(argv[1], "leak") == 0) {
        leak_orders();
    } else if (strcmp(argv[1], "double") == 0) {
        double_release();
    } else if (strcmp(argv[1], "after") == 0) {
        read_after_release();
    } else if (strcmp(argv[1], "past") == 0) {
        write_past_the_end();
    } else if (strcmp(argv[1], "unwritten") == 0) {
        read_unwritten();
    } else {
        print_usage(argv[0]);
        return 1;
    }
    printf("Done. Nothing looks wrong.\n");
    return 0;
}
