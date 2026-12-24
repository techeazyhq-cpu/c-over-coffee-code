#include <stdio.h>

static void test_one(void)
{
    int count = 0;

    for (int i = 0; i < 10; i += 3) {
        count++;
    }
    printf("1: count = %d\n", count);
}

static void test_two(void)
{
    int i = 10;

    while (i > 0) {
        i -= 4;
    }
    printf("2: i = %d\n", i);
}

static void test_three(void)
{
    int times = 0;

    do {
        times++;
    } while (times < 0);
    printf("3: times = %d\n", times);
}

static void test_four(void)
{
    int sum = 0;

    for (int i = 1; i <= 6; i++) {
        if (i % 2 == 0) {
            continue;
        }
        if (i > 4) {
            break;
        }
        sum += i;
    }
    printf("4: sum = %d\n", sum);
}

static void test_five(void)
{
    int stars = 0;

    for (int row = 1; row <= 3; row++) {
        for (int column = 1; column <= row; column++) {
            stars++;
        }
    }
    printf("5: stars = %d\n", stars);
}

int main(void)
{
    test_one();
    test_two();
    test_three();
    test_four();
    test_five();
    return 0;
}
