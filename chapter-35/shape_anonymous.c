#include <stdio.h>

enum shape_kind {
    SHAPE_CIRCLE,
    SHAPE_RECTANGLE
};

/* C11: an anonymous union. Its members belong to the struct itself. */
struct shape {
    enum shape_kind kind;
    union {
        double radius;
        struct {
            double width;
            double height;
        };
    };
};

static double area(const struct shape *const shape)
{
    const double pi = 3.14159265358979;

    switch (shape->kind) {
    case SHAPE_CIRCLE:
        return pi * shape->radius * shape->radius;
    case SHAPE_RECTANGLE:
        return shape->width * shape->height;
    }
    return 0.0;
}

int main(void)
{
    const struct shape round_table = {.kind = SHAPE_CIRCLE, .radius = 0.5};
    const struct shape long_table = {
        .kind = SHAPE_RECTANGLE, .width = 1.5, .height = 0.8};

    printf("round table: %.3f square metres\n", area(&round_table));
    printf("long table : %.3f square metres\n", area(&long_table));
    printf("sizeof(struct shape) = %zu\n", sizeof(struct shape));
    return 0;
}
