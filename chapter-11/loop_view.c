int count_up(const int limit)
{
    int total = 0;
    int number = 1;

    while (number <= limit) {
        total += number;
        number++;
    }
    return total;
}
