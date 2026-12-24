#include <stdio.h>

static void show_frame(const char name[], const void *const frame_top,
                       const void *const return_to, const void *const local)
{
    printf("%-12s frame top %p  returns to %p  local at %p\n",
           name, frame_top, return_to, local);
}

static void grind_beans(const int grams)
{
    const int grams_copy = grams;

    show_frame("grind_beans", __builtin_frame_address(0),
               __builtin_return_address(0), &grams_copy);
}

static void make_latte(const int grams)
{
    const int grams_copy = grams;

    show_frame("make_latte", __builtin_frame_address(0),
               __builtin_return_address(0), &grams_copy);
    grind_beans(grams);
}

int main(void)
{
    printf("grind_beans starts at %p\n", (const void *)grind_beans);
    printf("make_latte starts at  %p\n", (const void *)make_latte);
    make_latte(18);
    return 0;
}
