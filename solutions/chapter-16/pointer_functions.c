#include <stdio.h>

#define FAILED (-1)
#define OK 0

static void double_it(int *value)
{
    *value = *value * 2;
}

/* Writes the answers through the slips. Returns -1 for a blank slip. */
static int min_max(const int first, const int second, int *smaller, int *larger)
{
    if (smaller == NULL || larger == NULL) {
        return FAILED;
    }
    *smaller = first < second ? first : second;
    *larger = first < second ? second : first;
    return OK;
}

static void rotate_left(int *a, int *b, int *c)
{
    const int first_value = *a;

    *a = *b;
    *b = *c;
    *c = first_value;
}

/* The slip tells the reader at the call site: the bill can change. */
static void add_tip(double *bill, const double tip)
{
    *bill += tip;
}

/* Returns 0 on success, -1 for no number or a negative number. */
static int read_count(int *count)
{
    int typed = 0;

    printf("How many cups? ");
    if (scanf("%d", &typed) != 1 || typed < 0) {
        return FAILED;
    }
    *count = typed;
    return OK;
}

/* scanf needs %lf for a double, because it stores through a slip. */
static int read_price(double *price)
{
    printf("Price? ");
    return scanf("%lf", price) == 1 ? OK : FAILED;
}

/* reset: two fixes for the friend's function. */
static int reset_by_return(const int count)
{
    (void)count;
    return 0;
}

static void reset_by_slip(int *count)
{
    *count = 0;
}

int main(void)
{
    int cups = 5;

    double_it(&cups);
    double_it(&cups);
    printf("double twice: %d\n", cups);                   /* 20 */

    int smaller = 0;
    int larger = 0;
    min_max(4, 9, &smaller, &larger);
    printf("min_max(4, 9): %d %d\n", smaller, larger);
    min_max(9, 4, &smaller, &larger);
    printf("min_max(9, 4): %d %d\n", smaller, larger);
    printf("blank slip: %d\n", min_max(4, 9, NULL, &larger));

    int a = 1;
    int b = 2;
    int c = 3;
    rotate_left(&a, &b, &c);
    printf("rotate_left: %d %d %d\n", a, b, c);           /* 2 3 1 */

    double bill = 20.0;
    add_tip(&bill, 3.0);
    printf("bill: %.2f\n", bill);

    int count = 0;
    const int count_result = read_count(&count);
    printf("read_count -> %d (%d)\n", count_result, count);
    double price = 0.0;
    const int price_result = read_price(&price);
    printf("read_price -> %d (%.2f)\n", price_result, price);

    int box = 7;
    box = reset_by_return(box);
    printf("reset by return: %d\n", box);
    box = 7;
    reset_by_slip(&box);
    printf("reset by slip: %d\n", box);
    return 0;
}
