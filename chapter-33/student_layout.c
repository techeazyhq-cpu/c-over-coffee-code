#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>

#define NAME_SIZE 18

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

int main(void)
{
    const size_t sum_of_fields = NAME_SIZE + sizeof(int) + sizeof(double);

    printf("sum of the fields : %zu bytes\n", sum_of_fields);
    printf("sizeof(struct student): %zu bytes\n", sizeof(struct student));
    printf("alignment of the box  : %zu\n", alignof(struct student));
    printf("  name        at %zu\n", offsetof(struct student, name));
    printf("  roll_number at %zu\n", offsetof(struct student, roll_number));
    printf("  marks       at %zu\n", offsetof(struct student, marks));
    return 0;
}
