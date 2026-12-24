#include <stdio.h>
#include <string.h>

#define GUEST_COUNT 3
#define NAME_SIZE 16

typedef struct guest {
    char name[NAME_SIZE];
    int table_number;
} guest_t;

static const guest_t *find_guest(const guest_t guests[], const int count,
                                 const char name[])
{
    for (int i = 0; i < count; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            return &guests[i];
        }
    }
    return NULL;
}

static void show_table(const guest_t guests[], const int count,
                       const char name[])
{
    const guest_t *guest = find_guest(guests, count, name);

    if (guest == NULL) {
        printf("%s is not on the list\n", name);
        return;
    }
    printf("%s sits at table %d\n", name, guest->table_number);
}

int main(const int argc, const char *const argv[])
{
    const guest_t guests[GUEST_COUNT] = {
        {"Asha", 4}, {"Ben", 2}, {"Chitra", 7}
    };
    const char *const wanted = (argc > 1) ? argv[1] : "Asha";

    printf("Looking for %s...\n", wanted);
    show_table(guests, GUEST_COUNT, wanted);
    return 0;
}
