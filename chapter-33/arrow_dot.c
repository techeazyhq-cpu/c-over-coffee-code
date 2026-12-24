#include <stdio.h>

#define NAME_SIZE 18

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

int main(void)
{
    struct student asha = {"Asha", 101, 78.5};
    struct student *const pointer = &asha;

    printf("asha.marks        = %.2f\n", asha.marks);
    printf("(*pointer).marks  = %.2f\n", (*pointer).marks);
    printf("pointer->marks    = %.2f\n", pointer->marks);

    pointer->marks = pointer->marks + 5.0;
    printf("after the bonus   = %.2f\n", asha.marks);

    printf("address of the box   : %p\n", (void *)pointer);
    printf("address of the marks : %p\n", (void *)&pointer->marks);
    return 0;
}
