#include <stdio.h>

#include "config.h"
#include "util.h"

int main(void)
{
    printf("%s: the larger of 4 and 9 is %d\n", SHOP_NAME, util_larger(4, 9));
    return 0;
}
