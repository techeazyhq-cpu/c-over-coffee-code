#include "use_b.h"

#include <stdio.h>

#include "counter.h"

void use_b(void)
{
    printf("use_b: counter_next() gives %d\n", counter_next());
}
