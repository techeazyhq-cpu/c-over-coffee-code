#include <stdio.h>
#include <string.h>

#define NAME_SIZE 18

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

int main(void)
{
    struct student asha = {"Asha", 101, 78.5};
    struct student copy = asha;           /* every byte is copied */

    strcpy(copy.name, "Ashok");
    copy.marks = 55.0;

    printf("asha: %s %.2f at %p\n", asha.name, asha.marks, (void *)&asha);
    printf("copy: %s %.2f at %p\n", copy.name, copy.marks, (void *)&copy);

    /* An array cannot be assigned, but inside a struct it is copied. */
    char first[NAME_SIZE] = "Ravi";
    char second[NAME_SIZE];

    /* second = first;   would not compile: arrays are not assignable */
    memcpy(second, first, sizeof second);
    printf("second: %s\n", second);
    return 0;
}
