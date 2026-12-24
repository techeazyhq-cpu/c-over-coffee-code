#include <stdarg.h>
#include <stdio.h>

/* Same peek as before (x86-64 Linux, System V). Not code to ship. */
struct va_list_peek {
    unsigned int gp_offset;
    unsigned int fp_offset;
    void *overflow_arg_area;
    void *reg_save_area;
};

static void show(const char label[], va_list dishes)
{
    const struct va_list_peek *const peek = (const void *)dishes;
    printf("%-22s gp_offset = %2u   fp_offset = %3u\n", label,
           peek->gp_offset, peek->fp_offset);
}

static void read_both(const int count, ...)
{
    va_list dishes;
    va_start(dishes, count);
    show("after start:", dishes);

    const int whole = va_arg(dishes, int);
    show("after va_arg int:", dishes);

    const double fraction = va_arg(dishes, double);
    show("after va_arg double:", dishes);

    printf("whole = %d, fraction = %.2f\n", whole, fraction);
    va_end(dishes);
}

int main(void)
{
    read_both(2, 7, 2.5);
    return 0;
}
