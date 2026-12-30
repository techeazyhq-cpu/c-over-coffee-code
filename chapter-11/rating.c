#include <stdio.h>

#define LOWEST_RATING 1
#define HIGHEST_RATING 5
#define LINE_CAPACITY 32

static int read_rating(void)
{
    char line[LINE_CAPACITY];
    int rating = 0;

    do {
        printf("Rate our coffee (%d to %d): ", LOWEST_RATING, HIGHEST_RATING);
        if (fgets(line, sizeof line, stdin) == NULL) {
            return 0;
        }
        if (sscanf(line, "%d", &rating) != 1) {
            rating = 0;
        }
    } while (rating < LOWEST_RATING || rating > HIGHEST_RATING);

    return rating;
}

int main(void)
{
    const int rating = read_rating();

    if (rating == 0) {
        printf("\nNo rating given\n");
    } else {
        printf("Thank you! You gave us %d out of %d\n", rating, HIGHEST_RATING);
    }
    return 0;
}
