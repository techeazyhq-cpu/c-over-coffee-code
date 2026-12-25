#include <limits.h>
#include <stdio.h>

int main(void)
{
    printf("char:               %zu byte,  %d to %d\n",
           sizeof(char), CHAR_MIN, CHAR_MAX);
    printf("signed char:        %zu byte,  %d to %d\n",
           sizeof(signed char), SCHAR_MIN, SCHAR_MAX);
    printf("unsigned char:      %zu byte,  0 to %d\n",
           sizeof(unsigned char), UCHAR_MAX);
    printf("short:              %zu bytes, %d to %d\n",
           sizeof(short), SHRT_MIN, SHRT_MAX);
    printf("unsigned short:     %zu bytes, 0 to %d\n",
           sizeof(unsigned short), USHRT_MAX);
    printf("int:                %zu bytes, %d to %d\n",
           sizeof(int), INT_MIN, INT_MAX);
    printf("unsigned int:       %zu bytes, 0 to %u\n",
           sizeof(unsigned int), UINT_MAX);
    printf("long:               %zu bytes, %ld to %ld\n",
           sizeof(long), LONG_MIN, LONG_MAX);
    printf("unsigned long:      %zu bytes, 0 to %lu\n",
           sizeof(unsigned long), ULONG_MAX);
    printf("long long:          %zu bytes, %lld to %lld\n",
           sizeof(long long), LLONG_MIN, LLONG_MAX);
    printf("unsigned long long: %zu bytes, 0 to %llu\n",
           sizeof(unsigned long long), ULLONG_MAX);
    printf("float:              %zu bytes\n", sizeof(float));
    printf("double:             %zu bytes\n", sizeof(double));
    return 0;
}
