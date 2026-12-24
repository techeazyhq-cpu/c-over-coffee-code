#include <stdio.h>

/* Cup sizes in millilitres: we choose every value ourselves. */
enum cup_size {
    CUP_SMALL_ML = 150,
    CUP_MEDIUM_ML = 250,
    CUP_LARGE_ML = 350
};

/* Only the first value is given. The rest count up by one. */
enum weekday {
    MONDAY = 1,
    TUESDAY,
    WEDNESDAY,
    THURSDAY,
    FRIDAY,
    SATURDAY,
    SUNDAY
};

/* Two names may share one value, and a count can ride along at the end. */
enum order_state {
    ORDER_PLACED,
    ORDER_BREWING,
    ORDER_READY,
    ORDER_SERVED,
    ORDER_DONE = ORDER_SERVED,
    ORDER_STATE_COUNT
};

int main(void)
{
    printf("a large cup holds %d ml\n", CUP_LARGE_ML);
    printf("WEDNESDAY = %d, SUNDAY = %d\n", WEDNESDAY, SUNDAY);
    printf("ORDER_SERVED = %d, ORDER_DONE = %d\n", ORDER_SERVED, ORDER_DONE);
    printf("ORDER_STATE_COUNT = %d\n", ORDER_STATE_COUNT);
    return 0;
}
