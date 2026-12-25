#include <stdio.h>

#include "broken.h"
#include "helper.h"      /* includes broken.h a second time */

int helper_double_limit(void)
{
    return 2 * bank_limit_cents();
}

int main(void)
{
    printf("limit %d, double %d\n", bank_limit_cents(), helper_double_limit());
    return 0;
}
