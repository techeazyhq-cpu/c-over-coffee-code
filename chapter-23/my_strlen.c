#include <stddef.h>
#include <stdio.h>

size_t my_strlen(const char *const text)
{
    size_t length = 0;

    while (text[length] != '\0') {
        length++;
    }
    return length;
}

int main(void)
{
    const char drink[] = "Latte";
    const char empty[] = "";

    printf("\"%s\" has %zu letters and takes %zu bytes\n",
           drink, my_strlen(drink), sizeof drink);
    printf("\"%s\" has %zu letters and takes %zu bytes\n",
           empty, my_strlen(empty), sizeof empty);
    return 0;
}
