#define TABLE_COUNT 4

static const int table[TABLE_COUNT] = {10, 20, 30, 40};

int will_overflow_after_add(const int value)
{
    return value + 1 < value;
}

int exists_in_table(const int wanted)
{
    for (int i = 0; i <= TABLE_COUNT; i++) {
        if (table[i] == wanted) {
            return 1;
        }
    }
    return 0;
}
