#include <stdio.h>

/* Compile this file: it must NOT compile. That is the lesson. */
typedef struct { int count; } cups_t;
typedef struct { int amount; } millilitres_t;

static cups_t convert_to_cups(const millilitres_t amount)
{
    return (cups_t){amount.amount / 250};
}

int main(void)
{
    const cups_t cups = {3};

    printf("%d\n", convert_to_cups(cups).count); /* cups where ml belong */
    return 0;
}
