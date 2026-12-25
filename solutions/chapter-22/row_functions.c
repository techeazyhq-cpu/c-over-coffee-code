#include <stddef.h>
#include <stdio.h>

#define CLASS_SIZE 5
#define PRICE_COUNT 4
#define PASS_LIMIT 70
#define EVEN_COUNT 6
#define ODD_COUNT 5

static int sum_marks(const int *const marks, const size_t count)
{
    int total = 0;

    for (size_t i = 0; i < count; i++) {
        total += marks[i];
    }
    return total;
}

static size_t count_above(const int *const marks, const size_t count,
                          const int limit)
{
    size_t above = 0;

    for (size_t i = 0; i < count; i++) {
        if (marks[i] > limit) {
            above++;
        }
    }
    return above;
}

static void print_prices(const char label[], const double *const prices,
                         const size_t count)
{
    printf("%-7s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %.2f", prices[i]);
    }
    printf("\n");
}

static void scale_prices(double *const prices, const size_t count,
                         const double factor)
{
    for (size_t i = 0; i < count; i++) {
        prices[i] *= factor;
    }
}

static void copy_row(const int *const source, int *const destination,
                     const size_t count)
{
    for (size_t i = 0; i < count; i++) {
        destination[i] = source[i];
    }
}

/* Returns a pointer to the first locker holding wanted, or NULL. */
static const int *find_value(const int *const marks, const size_t count,
                             const int wanted)
{
    for (size_t i = 0; i < count; i++) {
        if (marks[i] == wanted) {
            return &marks[i];
        }
    }
    return NULL;
}

static void reverse_row(int *const marks, const size_t count)
{
    if (count < 2) {
        return;
    }
    int *front = marks;
    int *back = marks + count - 1;

    while (front < back) {
        const int held = *front;

        *front = *back;
        *back = held;
        front++;
        back--;
    }
}

static void print_row(const int *const row, const size_t count)
{
    for (size_t i = 0; i < count; i++) {
        printf("%d ", row[i]);
    }
    printf("\n");
}

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};

    printf("sum of all: %d, of the last three: %d\n",
           sum_marks(marks, CLASS_SIZE), sum_marks(marks + 2, 3));
    printf("above %d: %zu\n", PASS_LIMIT, count_above(marks, CLASS_SIZE, PASS_LIMIT));

    double prices[PRICE_COUNT] = {2.5, 3.0, 3.5, 4.0};
    print_prices("before", prices, PRICE_COUNT);
    scale_prices(prices, PRICE_COUNT, 1.1);
    print_prices("after", prices, PRICE_COUNT);

    int copy[CLASS_SIZE];
    copy_row(marks, copy, CLASS_SIZE);
    copy[0] = 0;
    printf("source[0] = %d, copy[0] = %d\n", marks[0], copy[0]);

    const int *const found = find_value(marks, CLASS_SIZE, 91);
    if (found != NULL) {
        printf("91 is in locker %td\n", found - marks);
    }
    printf("100 is %s\n", find_value(marks, CLASS_SIZE, 100) == NULL ? "not there" : "there");

    int even_row[EVEN_COUNT] = {1, 2, 3, 4, 5, 6};
    int odd_row[ODD_COUNT] = {1, 2, 3, 4, 5};
    reverse_row(even_row, EVEN_COUNT);
    reverse_row(odd_row, ODD_COUNT);
    print_row(even_row, EVEN_COUNT);
    print_row(odd_row, ODD_COUNT);
    return 0;
}
