#include <stdio.h>
#include <string.h>

int main(void)
{
    char pw[] = "latte-2026";

    printf("%zu letters\n", strlen(pw));
    explicit_bzero(pw, sizeof pw);   /* the compiler may not drop this */
    return 0;
}
