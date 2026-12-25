/* Exercise 34: the price of a large order, with overflow checking.
   Uses <stdckdint.h> when the compiler has it (Clang 18 does, GCC 13 does
   not) and a hand-written check when it does not.
   Build: clang -std=c23 ...   or   gcc -std=c11 ...   or add -DFORCE_HAND */
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

#if defined(__has_include) && !defined(FORCE_HAND)
    #if __has_include(<stdckdint.h>)
        #include <stdckdint.h>
        #define HAVE_CKD 1
    #endif
#endif
#ifndef HAVE_CKD
    #define HAVE_CKD 0
#endif

/* Returns true when the multiplication overflowed (same meaning as ckd_mul). */
static bool multiply_overflows(int *const result, const int left,
                               const int right)
{
#if HAVE_CKD
    return ckd_mul(result, left, right);
#else
    if (left > 0 && right > 0 && left > INT_MAX / right) {
        return true;
    }
    if (left > 0 && right < 0 && right < INT_MIN / left) {
        return true;
    }
    if (left < 0 && right > 0 && left < INT_MIN / right) {
        return true;
    }
    if (left < 0 && right < 0 && left != 0 && right < INT_MAX / left) {
        return true;
    }
    *result = left * right;
    return false;
#endif
}

static void report_order(const int price_cents, const int quantity)
{
    int total_cents = 0;

    if (multiply_overflows(&total_cents, price_cents, quantity)) {
        printf("order of %d x %d cents is too large to price\n", quantity,
               price_cents);
        return;
    }
    printf("order of %d x %d cents = %d cents\n", quantity, price_cents,
           total_cents);
}

int main(void)
{
    printf("checked with %s\n", HAVE_CKD ? "ckd_mul" : "the hand-written test");
    report_order(350, 120);
    report_order(350, 6000000);
    report_order(-350, 6000000);
    report_order(INT_MAX, 1);
    report_order(INT_MIN, -1);
    return 0;
}
