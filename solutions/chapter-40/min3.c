/* Exercise 31: MIN3 as a safe macro, and the same job as a function. */
#include <stdio.h>

#define MIN2(a, b) (((a) < (b)) ? (a) : (b))
#define MIN3(a, b, c) MIN2(MIN2((a), (b)), (c))

static inline int min3_int(const int a, const int b, const int c)
{
    int smallest = a;

    if (b < smallest) {
        smallest = b;
    }
    if (c < smallest) {
        smallest = c;
    }
    return smallest;
}

int main(void)
{
    const int x = 7;
    const int y = 3;
    const int z = 5;

    printf("MIN3(7, 3, 5)     = %d\n", MIN3(x, y, z));
    printf("MIN3(x + 1, y * 4, z - 4) = %d\n", MIN3(x + 1, y * 4, z - 4));

    int a = 4;
    int b = 2;
    int c = 9;
    const int by_function = min3_int(a++, b++, c++);

    printf("min3_int(a++, b++, c++) = %d, then a=%d b=%d c=%d\n", by_function, a, b, c);

    a = 4;
    b = 2;
    c = 9;
    const int by_macro = MIN3(a++, b++, c++);

    printf("MIN3(a++, b++, c++)     = %d, then a=%d b=%d c=%d\n", by_macro, a, b, c);
    return 0;
}
