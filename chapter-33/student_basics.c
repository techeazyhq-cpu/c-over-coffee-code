#include <stdio.h>

#define NAME_SIZE 18

/* One paper form: three labelled boxes, in a fixed order. */
struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

static void print_student(const struct student *const student)
{
    printf("%-8s roll %3d  marks %6.2f\n",
           student->name, student->roll_number, student->marks);
}

int main(void)
{
    /* Positional: values in the order the fields were declared. */
    const struct student asha = {"Asha", 101, 78.5};

    /* Designated: each value names its box. Order no longer matters. */
    const struct student ravi = {
        .marks = 91.0,
        .name = "Ravi",
        .roll_number = 102,
    };

    /* Empty braces: every field becomes zero. */
    struct student blank = {0};

    printf("asha.name        = %s\n", asha.name);
    printf("asha.roll_number = %d\n", asha.roll_number);
    printf("asha.marks       = %.2f\n", asha.marks);
    print_student(&asha);
    print_student(&ravi);

    blank.roll_number = 103;
    print_student(&blank);
    return 0;
}
