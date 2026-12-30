#include <stdio.h>

#define NAME_SIZE 18
#define CURVE_MARKS 5.0

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

/* Promises to only read, then tries to write. The compiler refuses. */
static void curve_marks(const struct student *const student)
{
    student->marks += CURVE_MARKS;
}

int main(void)
{
    struct student asha = {"Asha", 101, 78.5};

    curve_marks(&asha);
    printf("%.2f\n", asha.marks);
    return 0;
}
