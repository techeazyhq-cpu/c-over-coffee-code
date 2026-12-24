#include <stdio.h>

static void describe(const char choice)
{
    switch (choice) {
    case 'e':
        printf("espresso: small and strong\n");
    case 'l':
        printf("latte: milky and mild\n");
    case 'c':
        printf("cappuccino: foamy and light\n");
        break;
    default:
        printf("unknown choice\n");
        break;
    }
}

int main(void)
{
    describe('e');
    return 0;
}
