#include <math.h>
#include <stdio.h>

struct point {
    double x;
    double y;
};

struct rectangle {
    struct point bottom_left;
    struct point top_right;
};

struct fraction {
    long numerator;
    long denominator;
};

static double distance(const struct point *const first,
                       const struct point *const second)
{
    const double dx = second->x - first->x;
    const double dy = second->y - first->y;

    return sqrt(dx * dx + dy * dy);
}

static double area(const struct rectangle *const box)
{
    return (box->top_right.x - box->bottom_left.x)
         * (box->top_right.y - box->bottom_left.y);
}

static int contains(const struct rectangle *const box,
                    const struct point *const point)
{
    return point->x >= box->bottom_left.x && point->x <= box->top_right.x
        && point->y >= box->bottom_left.y && point->y <= box->top_right.y;
}

/* Returns a new box by value: a small struct is cheap to copy. */
static struct fraction add_fractions(const struct fraction left,
                                     const struct fraction right)
{
    const struct fraction sum = {
        .numerator = left.numerator * right.denominator
                   + right.numerator * left.denominator,
        .denominator = left.denominator * right.denominator,
    };

    return sum;
}

static void print_fraction(const struct fraction *const fraction)
{
    printf("%ld/%ld\n", fraction->numerator, fraction->denominator);
}

int main(void)
{
    const struct point origin = {0.0, 0.0};
    const struct point corner = {3.0, 4.0};
    const struct rectangle box = {{0.0, 0.0}, {3.0, 4.0}};
    const struct point inside = {1.0, 1.0};
    const struct point outside = {5.0, 1.0};

    printf("distance = %.1f\n", distance(&origin, &corner));
    printf("area = %.1f\n", area(&box));
    printf("inside: %d, outside: %d\n", contains(&box, &inside),
           contains(&box, &outside));

    const struct fraction half = {1, 2};
    const struct fraction third = {1, 3};
    const struct fraction sum = add_fractions(half, third);

    print_fraction(&sum);
    return 0;
}
