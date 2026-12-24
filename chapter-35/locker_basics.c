#include <stdio.h>

#define LOCKER_BYTES 4

/* One locker. Whole, decimal and bytes are three ways to use it. */
union locker {
    int whole;
    float decimal;
    unsigned char bytes[LOCKER_BYTES];
};

int main(void)
{
    union locker box;

    printf("sizeof(int)           = %zu\n", sizeof(int));
    printf("sizeof(float)         = %zu\n", sizeof(float));
    printf("sizeof(union locker)  = %zu\n", sizeof(union locker));

    printf("address of whole      = %p\n", (const void *)&box.whole);
    printf("address of decimal    = %p\n", (const void *)&box.decimal);
    printf("address of bytes      = %p\n", (const void *)&box.bytes);

    box.decimal = 3.14159274f;
    printf("\nstored decimal        = %.7f\n", box.decimal);
    printf("the same bytes as int = %d (0x%08X)\n",
           box.whole, (unsigned int)box.whole);
    for (int i = 0; i < LOCKER_BYTES; i++) {
        printf("bytes[%d]              = 0x%02X\n", i, box.bytes[i]);
    }
    return 0;
}
