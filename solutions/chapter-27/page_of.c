#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

#define PAGE_BITS 12   /* 4096 = 2^12 bytes */

int first_global = 1;
int second_global = 2;

static uintptr_t page_of(const void *const address)
{
    const uintptr_t mask = ((uintptr_t)1 << PAGE_BITS) - 1;

    return (uintptr_t)address & ~mask;      /* clear the low 12 bits */
}

int main(void)
{
    printf("first_global  %p is in page %#" PRIxPTR "\n",
           (const void *)&first_global, page_of(&first_global));
    printf("second_global %p is in page %#" PRIxPTR "\n",
           (const void *)&second_global, page_of(&second_global));
    return 0;
}
