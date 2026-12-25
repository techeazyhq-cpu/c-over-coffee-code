#include <stdio.h>

#include "counter.h"
#include "use_a.h"
#include "use_b.h"

int main(void)
{
    use_a();
    use_b();
    counter_reset();
    printf("main:  after counter_reset(), counter_next() gives %d\n",
           counter_next());
    return 0;
}
