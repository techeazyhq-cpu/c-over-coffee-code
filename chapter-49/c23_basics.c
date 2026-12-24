#include <stdio.h>

static_assert(sizeof(int) >= 4);            /* no message needed in C23 */

constexpr int TABLE_COUNT = 12;             /* a real compile-time constant */
constexpr int SEAT_COUNT = TABLE_COUNT * 4; /* so it can size an array */

int main(void)
{
    bool is_open = true;                    /* bool, true, false: keywords */
    int *spare_tray = nullptr;              /* the null pointer, finally typed */
    int seats[SEAT_COUNT] = {};             /* an empty initializer: all zero */
    auto big_order = 1'250'000;             /* auto takes the type: int */
    const int flags = 0b0000'1010;          /* binary literal, digit separator */
    typeof(big_order) copy = big_order;     /* typeof: "same type as that" */

    printf("open=%d, spare_tray is null: %d\n", is_open, spare_tray == nullptr);
    printf("seats: %d, first seat: %d\n", SEAT_COUNT, seats[0]);
    printf("big order %d, copy %d, flags %d\n", big_order, copy, flags);
    return 0;
}
