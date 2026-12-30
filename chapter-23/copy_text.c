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

/* Copies as much of source as fits in capacity bytes,
   and always ends with '\0'.
   Returns how many letters were stored (not counting the '\0'). */
size_t copy_text(char *const destination,
                 const size_t capacity,
                 const char *const source)
{
    size_t i = 0;

    if (capacity == 0) {
        return 0;
    }
    while (i < capacity - 1 && source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
    return i;
}

int main(void)
{
    char small_cup[6];
    char big_cup[16];
    const char order[] = "Cappuccino";

    const size_t stored_small = copy_text(small_cup, sizeof small_cup, order);
    const size_t stored_big = copy_text(big_cup, sizeof big_cup, order);

    printf("small cup (%zu bytes): \"%s\", stored %zu of %zu letters\n",
           sizeof small_cup, small_cup, stored_small, my_strlen(order));
    printf("big cup   (%zu bytes): \"%s\", stored %zu of %zu letters\n",
           sizeof big_cup, big_cup, stored_big, my_strlen(order));
    return 0;
}
