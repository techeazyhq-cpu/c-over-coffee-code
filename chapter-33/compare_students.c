#include <stdio.h>
#include <string.h>

#define NAME_SIZE 18

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

/* if (a == b) does not compile for structs. Compare field by field. */
static int same_student(const struct student *const left,
                        const struct student *const right)
{
    return strcmp(left->name, right->name) == 0
        && left->roll_number == right->roll_number
        && left->marks == right->marks;
}

int main(void)
{
    struct student left;
    struct student right;

    /* Fill both boxes with different leftover bytes, then set the same
       field values. The padding bytes keep their different leftovers. */
    memset(&left, 0x00, sizeof left);
    memset(&right, 0xFF, sizeof right);
    memset(left.name, 0x00, sizeof left.name);   /* the name boxes match,   */
    memset(right.name, 0x00, sizeof right.name); /* so only padding differs */
    strcpy(left.name, "Asha");
    strcpy(right.name, "Asha");
    left.roll_number = right.roll_number = 101;
    left.marks = right.marks = 78.5;

    printf("same_student: %s\n", same_student(&left, &right) ? "yes" : "no");
    printf("memcmp == 0 : %s\n",
           memcmp(&left, &right, sizeof left) == 0 ? "yes" : "no");
    return 0;
}
