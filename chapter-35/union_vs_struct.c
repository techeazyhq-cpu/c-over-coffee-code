#include <stdalign.h>
#include <stdio.h>

#define TEXT_SIZE 10

/* Three fields side by side: every field has its own bytes. */
struct side_by_side {
    char text[TEXT_SIZE];
    int number;
    double decimal;
};

/* Three fields on top of each other: one set of bytes, three views. */
union on_top {
    char text[TEXT_SIZE];
    int number;
    double decimal;
};

int main(void)
{
    printf("sizeof(struct side_by_side) = %zu\n", sizeof(struct side_by_side));
    printf("sizeof(union on_top)        = %zu\n", sizeof(union on_top));
    printf("alignof(union on_top)       = %zu\n", alignof(union on_top));
    printf("\nlargest member is double    = %zu bytes\n", sizeof(double));
    printf("char text[%d] needs          = %zu bytes\n",
           TEXT_SIZE, sizeof(char[TEXT_SIZE]));
    return 0;
}
