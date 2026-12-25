#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define PAISE_PER_RUPEE 100
#define GST_PERCENT 18
#define PERCENT 100
#define ML_PER_CUP 250
#define BYTES_PER_LINE 16

typedef struct {
    double x;
    double y;
} point_t;

typedef struct {
    point_t top_left;
    point_t bottom_right;
} rectangle_t;

typedef struct fraction fraction_t;
struct fraction {
    long numerator;
    long denominator;
};

/* One-field structs: each is its own type, so mixing them is an error. */
typedef struct { int count; } cups_t;
typedef struct { int amount; } millilitres_t;

typedef unsigned char byte_t;
typedef unsigned long long money_in_paise_t;

typedef enum { MODE_READ, MODE_WRITE, MODE_APPEND } file_mode_t;

typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} colour_t;

static double distance(const point_t *const first, const point_t *const second)
{
    const double dx = second->x - first->x;
    const double dy = second->y - first->y;

    return sqrt(dx * dx + dy * dy);
}

static double area(const rectangle_t *const box)
{
    return (box->bottom_right.x - box->top_left.x)
         * (box->top_left.y - box->bottom_right.y);
}

static int contains(const rectangle_t *const box, const point_t *const point)
{
    return point->x >= box->top_left.x && point->x <= box->bottom_right.x
        && point->y <= box->top_left.y && point->y >= box->bottom_right.y;
}

static fraction_t add_fractions(const fraction_t left, const fraction_t right)
{
    const fraction_t sum = {
        left.numerator * right.denominator + right.numerator * left.denominator,
        left.denominator * right.denominator,
    };

    return sum;
}

static void print_fraction(const fraction_t *const fraction)
{
    printf("%ld/%ld\n", fraction->numerator, fraction->denominator);
}

static cups_t convert_to_cups(const millilitres_t amount)
{
    return (cups_t){amount.amount / ML_PER_CUP};
}

static void print_bytes(const size_t count, const byte_t data[const])
{
    for (size_t index = 0; index < count; index++) {
        printf("%02x%c", data[index],
               (index + 1) % BYTES_PER_LINE == 0 || index + 1 == count ? '\n' : ' ');
    }
}

/* Whole paise: the half paise is rounded to the nearest (round half up). */
static money_in_paise_t add_gst(const money_in_paise_t price)
{
    const money_in_paise_t tax = (price * GST_PERCENT + PERCENT / 2) / PERCENT;

    return price + tax;
}

static const char *mode_text(const file_mode_t mode)
{
    switch (mode) {
    case MODE_READ:
        return "r";
    case MODE_WRITE:
        return "w";
    case MODE_APPEND:
        return "a";
    }
    return "?";
}

static colour_t make_colour(const uint8_t red, const uint8_t green,
                            const uint8_t blue)
{
    const colour_t colour = {red, green, blue};

    return colour;
}

static uint8_t brighten_channel(const uint8_t channel, const int amount)
{
    const int sum = channel + amount;

    return (uint8_t)(sum > UINT8_MAX ? UINT8_MAX : sum);
}

static colour_t brighten(const colour_t colour, const int amount)
{
    return make_colour(brighten_channel(colour.red, amount),
                       brighten_channel(colour.green, amount),
                       brighten_channel(colour.blue, amount));
}

int main(void)
{
    const point_t origin = {0.0, 0.0};
    const point_t corner = {3.0, 4.0};
    const rectangle_t box = {{0.0, 4.0}, {3.0, 0.0}};
    const point_t inside = {1.0, 1.0};

    printf("distance %.1f, area %.1f, contains %d\n",
           distance(&origin, &corner), area(&box), contains(&box, &inside));

    const fraction_t sum = add_fractions((fraction_t){1, 2}, (fraction_t){1, 3});

    print_fraction(&sum);

    const millilitres_t jug = {750};

    printf("750 ml = %d cups\n", convert_to_cups(jug).count);
    /* convert_to_cups((cups_t){3}); would not compile: wrong struct type */

    const byte_t data[] = {0xDE, 0xAD, 0xBE, 0xEF, 0x00, 0x01};

    print_bytes(sizeof data, data);

    printf("add_gst(999) = %llu paise, add_gst(1000) = %llu paise\n",
           add_gst(999), add_gst(1000));
    printf("modes: %s %s %s\n", mode_text(MODE_READ), mode_text(MODE_WRITE),
           mode_text(MODE_APPEND));

    const colour_t colour = brighten(make_colour(10, 200, 250), 30);

    printf("colour %d %d %d, sizeof(colour_t) = %zu\n", colour.red,
           colour.green, colour.blue, sizeof(colour_t));
    printf("uint8_t : %zu byte,  max %u\n", sizeof(uint8_t), (unsigned)UINT8_MAX);
    printf("uint16_t: %zu bytes, max %u\n", sizeof(uint16_t), (unsigned)UINT16_MAX);
    printf("uint32_t: %zu bytes, max %lu\n", sizeof(uint32_t),
           (unsigned long)UINT32_MAX);
    return 0;
}
