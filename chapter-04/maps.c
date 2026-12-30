#include <stdio.h>

int main(void)
{
    FILE *f = fopen("/proc/self/maps", "r");
    if (f == NULL) {
        return 1;
    }
    char line[256];
    while (fgets(line, sizeof line, f))
        printf("%s", line);
    fclose(f);
    return 0;
}
