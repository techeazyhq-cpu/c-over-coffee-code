#include <stdio.h>

int main(void);

static void who_called(void)
{
    printf("return address is main + 0x%lx\n",
           (unsigned long)((const char *)__builtin_return_address(0)
                           - (const char *)main));
}

int main(void)
{
    who_called();
    return 0;
}
