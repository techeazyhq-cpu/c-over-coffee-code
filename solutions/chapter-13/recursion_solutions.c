#include <stdbool.h>
#include <stdio.h>

#define BASE 10
#define MEMO_SIZE 91   /* fib(90) is the largest that fits in 64 bits */

static unsigned long long gcd_calls = 0;
static unsigned long long hanoi_moves = 0;

/* only the position of the printf line moves. */
static void print_down(const int number)
{
    if (number == 0) {
        return;
    }
    printf("%d ", number);       /* before the call: 5 4 3 2 1 */
    print_down(number - 1);
}

static void print_up(const int number)
{
    if (number == 0) {
        return;
    }
    print_up(number - 1);
    printf("%d ", number);       /* after the call: 1 2 3 4 5 */
}

/* base case is exponent 0, and the answer is 1. */
static long long power(const int base, const int exponent)
{
    if (exponent == 0) {
        return 1;
    }
    return base * power(base, exponent - 1);
}

/* a better name for mystery, and the loop version. */
static int sum_of_digits(const int number)
{
    if (number == 0) {
        return 0;
    }
    return number % BASE + sum_of_digits(number / BASE);
}

static int sum_of_digits_loop(const int number)
{
    int rest = number;
    int sum = 0;

    while (rest > 0) {
        sum += rest % BASE;
        rest /= BASE;
    }
    return sum;
}

/* reverse order prints before the call, normal order after it. */
static void print_digits_reversed(const int number)
{
    if (number == 0) {
        return;
    }
    printf("%d\n", number % BASE);
    print_digits_reversed(number / BASE);
}

static void print_digits_in_order(const int number)
{
    if (number == 0) {
        return;
    }
    print_digits_in_order(number / BASE);
    printf("%d\n", number % BASE);
}

/* gcd with a call counter */
static int gcd(const int first, const int second)
{
    gcd_calls++;
    if (second == 0) {
        return first;
    }
    return gcd(second, first % second);
}

/* Hanoi with a move counter */
static void move_plates(const int plate_count)
{
    if (plate_count == 0) {
        return;
    }
    move_plates(plate_count - 1);
    hanoi_moves++;
    move_plates(plate_count - 1);
}

/* remember answers already worked out. */
static unsigned long long fib_memo(const int position,
                                   unsigned long long memo[])
{
    if (position <= 1) {
        return (unsigned long long)position;
    }
    if (memo[position] != 0) {
        return memo[position];
    }
    memo[position] = fib_memo(position - 1, memo) + fib_memo(position - 2, memo);
    return memo[position];
}

/* positions, not pointers. Base case: fewer than two letters. */
static bool is_palindrome(const char word[], const int first, const int last)
{
    if (first >= last) {
        return true;
    }
    if (word[first] != word[last]) {
        return false;
    }
    return is_palindrome(word, first + 1, last - 1);
}

int main(void)
{
    print_down(5);
    printf("\n");
    print_up(5);
    printf("\n");
    printf("power(2, 10) = %lld, power(5, 0) = %lld\n", power(2, 10), power(5, 0));
    printf("digits: %d %d\n", sum_of_digits(123), sum_of_digits_loop(123));
    print_digits_reversed(123);
    print_digits_in_order(123);

    gcd(48, 18);
    printf("gcd(48, 18) took %llu calls\n", gcd_calls);
    gcd_calls = 0;
    gcd(1000000, 1);
    printf("gcd(1000000, 1) took %llu calls\n", gcd_calls);

    for (int plates = 3; plates <= 5; plates++) {
        hanoi_moves = 0;
        move_plates(plates);
        printf("%d plates: %llu moves (2^n - 1 = %d)\n", plates, hanoi_moves,
               (1 << plates) - 1);
    }

    unsigned long long memo[MEMO_SIZE] = {0};
    printf("fib_memo(50) = %llu\n", fib_memo(50, memo));

    const char word[] = "level";
    printf("level: %d, coffee: %d\n", is_palindrome(word, 0, 4),
           is_palindrome("coffee", 0, 5));
    return 0;
}
