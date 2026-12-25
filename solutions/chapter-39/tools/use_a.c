#include "use_a.h"

#include <stdio.h>

#include "counter.h"

void use_a(void)
{
    printf("use_a: counter_next() gives %d\n", counter_next());
    printf("use_a: counter_next() gives %d\n", counter_next());
}
