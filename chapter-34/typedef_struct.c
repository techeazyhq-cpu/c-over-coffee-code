#include <stdio.h>

#define NAME_SIZE 18
#define CLASS_SIZE 3

/* Step 1: the design, with its tag. Step 2: a nickname for the whole
   two-word name. Now "student_t" means exactly "struct student". */
struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};
typedef struct student student_t;

static void print_student(const student_t *const student)
{
    printf("%-8s roll %3d  marks %6.2f\n",
           student->name, student->roll_number, student->marks);
}

static void swap_students(student_t *const left, student_t *const right)
{
    const student_t held = *left;

    *left = *right;
    *right = held;
}

int main(void)
{
    student_t class_list[CLASS_SIZE] = {
        {"Asha", 101, 78.5},
        {"Ravi", 102, 91.0},
        {"Meena", 103, 85.5},
    };

    swap_students(&class_list[0], &class_list[1]);
    for (size_t i = 0; i < CLASS_SIZE; i++) {
        print_student(&class_list[i]);
    }
    return 0;
}
