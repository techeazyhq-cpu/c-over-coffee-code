#include <stdio.h>

#define FREEZING_POINT_F 32.0
#define FAHRENHEIT_PER_CELSIUS 1.8
#define KM_PER_MILE 1.609344
#define TABLE_START 0
#define TABLE_END 100
#define TABLE_STEP 10

static int min_of_two(const int first, const int second)
{
    return first < second ? first : second;
}

static int min_of_three(const int first, const int second, const int third)
{
    return min_of_two(min_of_two(first, second), third);
}

static double celsius_to_fahrenheit(const double celsius)
{
    return celsius * FAHRENHEIT_PER_CELSIUS + FREEZING_POINT_F;
}

static double fahrenheit_to_celsius(const double fahrenheit)
{
    return (fahrenheit - FREEZING_POINT_F) / FAHRENHEIT_PER_CELSIUS;
}

/* Unit in: kilometres. Unit out: miles. */
static double kilometers_to_miles(const double kilometers)
{
    return kilometers / KM_PER_MILE;
}

/* Unit in: miles. Unit out: kilometres. */
static double miles_to_kilometers(const double miles)
{
    return miles * KM_PER_MILE;
}

/* add_tip as we wish it worked: it returns the new bill. */
static double add_tip(const double bill, const double tip)
{
    return bill + tip;
}

int main(void)
{
    printf("min: %d %d %d %d\n", min_of_three(5, 5, 5), min_of_three(-4, -9, -6),
           min_of_three(1, 2, 3), min_of_three(3, 1, 2));
    printf("min: %d %d\n", min_of_three(3, 2, 1), min_of_three(2, 3, 1));

    for (int celsius = TABLE_START; celsius <= TABLE_END; celsius += TABLE_STEP) {
        printf("%3d C = %5.1f F\n", celsius, celsius_to_fahrenheit(celsius));
    }
    printf("212 F = %.1f C\n", fahrenheit_to_celsius(212.0));

    printf("marathon: 42.195 km = %.3f miles\n", kilometers_to_miles(42.195));
    printf("half marathon: 13.1 miles = %.2f km\n", miles_to_kilometers(13.1));

    const double bill = 20.00;
    const double total = add_tip(bill, 3.00);
    printf("bill %.2f, total %.2f\n", bill, total);
    return 0;
}
