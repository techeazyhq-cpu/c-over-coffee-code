#include <stdio.h>

void c(void)
{
    printf("  inside c\n");
}

void b(void)
{
    printf(" inside b, calling c\n");
    c();
    printf(" back in b\n");
}

void a(void)
{
    printf("inside a, calling b\n");
    b();
    printf("back in a\n");
}

int main(void)
{
    printf("main starts\n");
    a();
    printf("main ends\n");
    return 0;
}
