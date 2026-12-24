#include <stdio.h>
#include <string.h>

#define NAME_SIZE 18
#define CLASS_SIZE 6

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

/* Higher marks first. On a tie, the name that comes first in the alphabet. */
static int comes_before(const struct student *const left,
                        const struct student *const right)
{
    if (left->marks != right->marks) {
        return left->marks > right->marks;
    }
    return strcmp(left->name, right->name) < 0;
}

static void swap_students(struct student *const first,
                          struct student *const second)
{
    const struct student held = *first;

    *first = *second;
    *second = held;
}

/* Selection sort: find the best of the rest, swap it into place. */
static void sort_by_marks(const size_t count, struct student list[const])
{
    for (size_t i = 0; i + 1 < count; i++) {
        size_t best = i;

        for (size_t j = i + 1; j < count; j++) {
            if (comes_before(&list[j], &list[best])) {
                best = j;
            }
        }
        if (best != i) {
            swap_students(&list[i], &list[best]);
        }
    }
}

static void print_list(const size_t count, const struct student list[const])
{
    for (size_t i = 0; i < count; i++) {
        printf("  %-8s roll %3d  marks %6.2f\n",
               list[i].name, list[i].roll_number, list[i].marks);
    }
}

int main(void)
{
    struct student class_list[CLASS_SIZE] = {
        {"Asha", 101, 78.5},
        {"Ravi", 102, 91.0},
        {"Meena", 103, 85.5},
        {"Karthik", 104, 91.0},
        {"Divya", 105, 67.25},
        {"Imran", 106, 85.5},
    };

    printf("Before:\n");
    print_list(CLASS_SIZE, class_list);
    sort_by_marks(CLASS_SIZE, class_list);
    printf("After:\n");
    print_list(CLASS_SIZE, class_list);
    return 0;
}
