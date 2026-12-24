#include <stdio.h>

[[nodiscard]] static int open_till(const int float_cents)
{
    return float_cents > 0 ? 0 : -1;       /* 0 means success */
}

[[deprecated("use open_till instead")]] static void old_open(void)
{
    puts("old way");
}

static int menu_price(const int size, [[maybe_unused]] const int debug_level)
{
    int price = 300;

    switch (size) {
    case 3:
        price += 80;
        [[fallthrough]];                    /* yes, large also pays for medium */
    case 2:
        price += 40;
        break;
    default:
        break;
    }
    return price;
}

int main(void)
{
    open_till(5000);                        /* result thrown away */
    old_open();
    printf("large costs %d\n", menu_price(3, 0));
    return 0;
}
