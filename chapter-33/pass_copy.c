#include <stdio.h>

#define NAME_SIZE 18
#define BONUS_MARKS 5.0

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

/* Gets its own copy of the whole box. The caller's box cannot change. */
static void add_bonus_to_copy(struct student student)
{
    student.marks += BONUS_MARKS;
    printf("  inside, the copy has %.2f\n", student.marks);
}

/* Gets the address of the caller's box. Changes the real one. */
static void add_bonus(struct student *const student)
{
    student->marks += BONUS_MARKS;
    printf("  inside, the real box has %.2f\n", student->marks);
}

/* Only reads. The const promise is checked by the compiler. */
static int is_pass(const struct student *const student)
{
    return student->marks >= 40.0;
}

/* Builds a box and hands back a copy of it. */
static struct student make_student(const char name[], const int roll_number,
                                   const double marks)
{
    struct student student = {.roll_number = roll_number, .marks = marks};
    size_t i = 0;

    while (name[i] != '\0' && i + 1 < NAME_SIZE) {
        student.name[i] = name[i];
        i++;
    }
    student.name[i] = '\0';
    return student;
}

int main(void)
{
    struct student asha = make_student("Asha", 101, 78.5);

    printf("before: %.2f\n", asha.marks);
    add_bonus_to_copy(asha);
    printf("after add_bonus_to_copy: %.2f\n", asha.marks);
    add_bonus(&asha);
    printf("after add_bonus:         %.2f\n", asha.marks);
    printf("%s passes? %s\n", asha.name, is_pass(&asha) ? "yes" : "no");
    return 0;
}
