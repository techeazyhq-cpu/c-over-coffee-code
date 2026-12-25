/* Exercise 25: the Chapter 33 student program, with designated initializers
   and a bool field. Build: gcc -std=c11 -Wall -Wextra -Wpedantic */
#include <stdbool.h>
#include <stdio.h>

#define NAME_SIZE 18
#define CLASS_SIZE 4
#define PASS_MARK 40.0

typedef struct {
    char   name[NAME_SIZE];
    int    roll_number;
    double marks;
    bool   passed;
} student_t;

static void print_student(const student_t *const student)
{
    printf("%-8s roll %3d  marks %6.2f  passed %s\n", student->name,
           student->roll_number, student->marks,
           student->passed ? "yes" : "no");
}

int main(void)
{
    /* Fields are named, so the order of the fields can change later. */
    const student_t class_list[CLASS_SIZE] = {
        {.name = "Asha", .roll_number = 101, .marks = 78.5, .passed = true},
        {.name = "Ravi", .roll_number = 102, .marks = 91.0, .passed = true},
        {.name = "Meena", .roll_number = 103, .marks = 35.5},
        {.name = "Karthik", .roll_number = 104, .marks = 67.25,
         .passed = 67.25 >= PASS_MARK},
    };

    for (int index = 0; index < CLASS_SIZE; index++) {
        print_student(&class_list[index]);
    }
    return 0;
}
