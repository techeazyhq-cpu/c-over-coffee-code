#include <stdio.h>
#include <stdlib.h>

#define BIG_BLOCK_BYTES (1024 * 1024)

const int opening_hour = 7;
int cups_sold = 120;
int tables_free;

static void open_shop(void)
{
}

static void show(const char *const label, const void *const address)
{
    printf("%-22s %p\n", label, address);
}

int main(void)
{
    static int visitors = 5;
    int cups_in_hand = 3;
    const char *const motto = "coffee first";
    char *const small_block = malloc(100);
    char *const big_block = malloc(BIG_BLOCK_BYTES);

    show("open_shop (code)", (const void *)open_shop);
    show("motto text (literal)", motto);
    show("opening_hour (const)", &opening_hour);
    show("cups_sold (data)", &cups_sold);
    show("visitors (static)", &visitors);
    show("tables_free (bss)", &tables_free);
    show("small malloc (heap)", small_block);
    show("big malloc (1 MiB)", big_block);
    show("cups_in_hand (stack)", &cups_in_hand);

    free(small_block);
    free(big_block);
    return 0;
}
