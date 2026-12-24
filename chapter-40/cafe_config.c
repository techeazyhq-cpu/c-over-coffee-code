#include <stdio.h>

#ifndef TAX_PERCENT
#define TAX_PERCENT 5
#endif

#if TAX_PERCENT < 0 || TAX_PERCENT > 100
#error "TAX_PERCENT must be between 0 and 100"
#endif

#if defined(__linux__)
#define PLATFORM_NAME "Linux"
#elif defined(_WIN32)
#define PLATFORM_NAME "Windows"
#else
#define PLATFORM_NAME "somewhere else"
#endif

#if __STDC_VERSION__ >= 201112L
#define STANDARD_NAME "C11 or newer"
#else
#define STANDARD_NAME "older than C11"
#endif

int main(void)
{
    const int price_cents = 200;
    const int tax_cents = price_cents * TAX_PERCENT / 100;

    printf("platform: %s\n", PLATFORM_NAME);
    printf("standard: %s\n", STANDARD_NAME);
    printf("price %d + tax %d = %d\n", price_cents, tax_cents,
           price_cents + tax_cents);
    return 0;
}
