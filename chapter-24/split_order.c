#include <stdio.h>
#include <string.h>

#define ORDER_SIZE 32

int main(void)
{
    char order[ORDER_SIZE] = "latte,mocha,tea";
    const char *const separators = ",";

    printf("before: %s\n", order);

    for (char *item = strtok(order, separators); item != NULL;
         item = strtok(NULL, separators)) {
        printf("item: %s\n", item);
    }
    printf("after:  %s\n", order);
    return 0;
}
