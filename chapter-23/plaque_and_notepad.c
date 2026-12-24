#include <stdio.h>

int main(void)
{
    const char *const plaque = "Latte";
    char notepad[] = "Latte";

    printf("sizeof plaque  = %zu  (a slip)\n", sizeof plaque);
    printf("sizeof notepad = %zu  (the whole row)\n", sizeof notepad);

    notepad[0] = 'l';
    printf("notepad now reads: %s\n", notepad);
    printf("plaque still reads: %s\n", plaque);
    return 0;
}
