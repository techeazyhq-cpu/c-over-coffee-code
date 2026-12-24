#include <stdio.h>

#define NAME_SIZE 18
#define CLASS_SIZE 3

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

int main(void)
{
    const struct student class_list[CLASS_SIZE] = {
        {"Asha", 101, 78.5}, {"Ravi", 102, 91.0}, {"Meena", 103, 85.5},
    };

    for (size_t i = 0; i < CLASS_SIZE; i++) {
        printf("class_list[%zu] starts at %p\n", i,
               (const void *)&class_list[i]);
    }
    printf("sizeof(struct student) = %zu\n", sizeof(struct student));
    printf("sizeof class_list      = %zu\n", sizeof class_list);
    return 0;
}
