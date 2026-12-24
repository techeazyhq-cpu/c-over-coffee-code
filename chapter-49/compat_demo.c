#include <stdio.h>
#include "compat.h"

NODISCARD static int pour_cup(const int millilitres)
{
    return millilitres > 0 ? 0 : -1;
}

static unsigned int count_open(const unsigned int open_mask)
{
#if HAVE_STDBIT
    return stdc_count_ones(open_mask);
#else
    unsigned int count = 0;

    for (unsigned int bits = open_mask; bits != 0; bits &= bits - 1) {
        count++;
    }
    return count;
#endif
}

int main(void)
{
    const int *spare = NULL_POINTER;
    const bool ready = pour_cup(200) == 0;

    printf("__STDC_VERSION__=%ldL ready=%d spare_is_null=%d open=%u\n",
           (long)__STDC_VERSION__, ready, spare == NULL_POINTER,
           count_open(0xF0u));
    return 0;
}
