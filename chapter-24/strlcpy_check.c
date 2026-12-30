#include <stdio.h>
#include <string.h>

#define CUP_SIZE 6

int main(void)
{
    char cup[CUP_SIZE];
    const size_t wanted = strlcpy(cup, "Cappuccino", sizeof cup);

    printf("cup holds \"%s\", and the full text needs %zu letters\n",
           cup, wanted);
    if (wanted >= sizeof cup) {
        printf("so the text was cut short\n");
    }
    return 0;
}
