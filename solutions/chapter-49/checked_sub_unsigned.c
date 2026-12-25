#include <stdckdint.h>
#include <stdio.h>
int main(void)
{
    unsigned int zero = 0u, left = 7u;
    if (ckd_sub(&left, zero, 1u)) {
        printf("ckd_sub(0u - 1u): overflow reported, stored %u\n", left);
    }
    return 0;
}
