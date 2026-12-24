#include <stdarg.h>
#include <stdio.h>

/* A look inside va_list on x86-64 Linux (System V). This copies the
 * layout from the ABI document. It is a peek, not code to ship. */
struct va_list_peek {
    unsigned int gp_offset;       /* next integer register slot, in bytes */
    unsigned int fp_offset;       /* next floating-point slot, in bytes   */
    void *overflow_arg_area;      /* next argument that lives on the stack */
    void *reg_save_area;          /* where the register copies were saved */
};

static void show_state(const char label[], va_list dishes)
{
    const struct va_list_peek *const peek = (const void *)dishes;
    printf("%-14s gp_offset = %2u   overflow area %s\n", label,
           peek->gp_offset,
           peek->gp_offset >= 48 ? "now in use" : "not used yet");
}

static void walk(const int count, ...)
{
    va_list dishes;
    va_start(dishes, count);
    show_state("after start:", dishes);

    for (int i = 0; i < count; i++) {
        (void)va_arg(dishes, int);
        char label[32];
        snprintf(label, sizeof label, "after dish %d:", i + 1);
        show_state(label, dishes);
    }

    va_end(dishes);
}

int main(void)
{
    walk(7, 11, 22, 33, 44, 55, 66, 77);
    return 0;
}
