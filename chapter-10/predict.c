#include <stdio.h>

static void test_one(const int x)
{
    if (x) {
        printf("1: true\n");
    } else {
        printf("1: false\n");
    }
}

static void test_two(const int a, const int b)
{
    if (a > 0)
        if (b > 0)
            printf("2: both\n");
        else
            printf("2: b is not positive\n");
}

static void test_three(const int n)
{
    switch (n) {
    case 1:
        printf("3: one\n");
    case 2:
        printf("3: two\n");
        break;
    case 3:
        printf("3: three\n");
    default:
        printf("3: other\n");
    }
}

static void test_four(void)
{
    int x = 5;

    if (x > 3 || ++x > 100) {
        printf("4: x is %d\n", x);
    }
}

int main(void)
{
    test_one(-4);
    test_two(1, 0);
    test_two(0, 1);
    test_three(1);
    test_three(3);
    test_three(9);
    test_four();
    printf("5: %d\n", (7 > 3) ? 10 : 20);
    return 0;
}
