#include <stdio.h>

int main(void)
{
    const double first = 0.1;
    const double second = 0.2;
    const double expected = 0.3;
    const double sum = first + second;

    printf("0.1 + 0.2 = %.1f\n", sum);
    printf("with more digits: %.20f\n", sum);
    printf("0.3 itself:       %.20f\n", expected);

    if (sum == expected) {
        printf("equal\n");
    } else {
        printf("NOT equal\n");
    }
    return 0;
}
