#include <stdio.h>

#include "colors.h"
#include "counter.h"
#include "use_a.h"
#include "use_b.h"

int main(void)
{
    use_a();
    use_b();
    for (int color = 0; color <= COLOR_COUNT; color++) {
        printf("color %d is %s\n", color, color_name((color_t)color));
    }
    printf("counter now at %d\n", counter_next());
    return 0;
}
