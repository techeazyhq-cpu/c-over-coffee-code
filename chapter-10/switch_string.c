#include <stdio.h>

int main(void)
{
    const char drink[] = "tea";

    switch (drink) {
    case "tea":
        printf("Masala tea coming up\n");
        break;
    default:
        printf("Unknown drink\n");
        break;
    }
    return 0;
}
