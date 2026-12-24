#include <stdio.h>
#include <string.h>

void login(void)
{
    char pw[] = "latte-2026";
    printf("len %zu\n", strlen(pw));
    memset(pw, 0, sizeof pw);
}
int main(void){ login(); return 0; }
