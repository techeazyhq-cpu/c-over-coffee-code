#include <stdio.h>

int main(void)
{
    FILE *f = fopen("/proc/self/maps", "r");
    char line[256];
    while (fgets(line, sizeof line, f))
        printf("%s", line);
    fclose(f);
    return 0;
}
