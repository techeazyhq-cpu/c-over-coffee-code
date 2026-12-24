#include <stdio.h>

void move_plates(const int plate_count, const char from_table,
                 const char to_table, const char spare_table)
{
    if (plate_count == 0) {
        return;
    }
    move_plates(plate_count - 1, from_table, spare_table, to_table);
    printf("Move plate %d from table %c to table %c\n",
           plate_count, from_table, to_table);
    move_plates(plate_count - 1, spare_table, to_table, from_table);
}

int main(void)
{
    move_plates(3, 'A', 'C', 'B');
    return 0;
}
