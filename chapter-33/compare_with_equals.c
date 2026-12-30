#include <stdio.h>

#define NAME_SIZE 18

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

int main(void)
{
    const struct student asha = {"Asha", 101, 78.5};
    const struct student copy = asha;

    if (asha == copy) {
        printf("the same\n");
    }
    return 0;
}
