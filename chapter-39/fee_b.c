#include <stdio.h>

#include "fee_with_body.h"

void print_fee_b(void)
{
    printf("fee b: %d\n", bank_fee_cents());
}
