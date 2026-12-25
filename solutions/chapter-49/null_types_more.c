#include <stddef.h>
#include <stdio.h>

#define TYPE_NAME(value) _Generic((value), \
    int:       "int",                      \
    void *:    "void *",                   \
    nullptr_t: "nullptr_t",                \
    default:   "something else")

int main(void)
{
    printf("0       is %s\n", TYPE_NAME(0));
    printf("NULL    is %s\n", TYPE_NAME(NULL));
    printf("nullptr is %s\n", TYPE_NAME(nullptr));
    printf("(char *)0 is %s\n", TYPE_NAME((char *)0));
    printf("false   is %s\n", TYPE_NAME(false));
    return 0;
}
