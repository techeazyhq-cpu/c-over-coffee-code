#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>
#include "check.h"

typedef struct {
    int cups_per_day;
    int price_cents;
} menu_t;

static menu_t menu;                     /* plain data, written once */
static atomic_bool menu_ready = false;  /* the "published" sign */

static void *write_menu(void *const unused)
{
    (void)unused;
    menu.cups_per_day = 120;
    menu.price_cents = 350;
    /* release: everything written above is visible to whoever sees true */
    atomic_store_explicit(&menu_ready, true, memory_order_release);
    return NULL;
}

static void *read_menu(void *const unused)
{
    (void)unused;
    /* acquire: pairs with the release above */
    while (!atomic_load_explicit(&menu_ready, memory_order_acquire)) {
    }
    printf("menu: %d cups, %d cents\n", menu.cups_per_day, menu.price_cents);
    return NULL;
}

int main(void)
{
    pthread_t writer;
    pthread_t reader;

    check_pthread(pthread_create(&reader, NULL, read_menu, NULL), "create");
    check_pthread(pthread_create(&writer, NULL, write_menu, NULL), "create");
    check_pthread(pthread_join(writer, NULL), "join");
    check_pthread(pthread_join(reader, NULL), "join");
    return 0;
}
