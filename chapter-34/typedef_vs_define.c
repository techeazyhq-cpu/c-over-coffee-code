#include <stdio.h>

#define TEXT_PTR_MACRO char *
typedef char *text_ptr_t;

int main(void)
{
    /* The macro pastes text, so this line becomes: char * first, second; */
    TEXT_PTR_MACRO first, second;
    /* The typedef is a real type name, so both are pointers. */
    text_ptr_t third, fourth;

    printf("sizeof(first)  = %zu\n", sizeof first);
    printf("sizeof(second) = %zu\n", sizeof second);
    printf("sizeof(third)  = %zu\n", sizeof third);
    printf("sizeof(fourth) = %zu\n", sizeof fourth);
    return 0;
}
