#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define SIDE 3
#define EMPTY_SQUARE ' '
#define ROWS 4
#define SEATS_PER_ROW 6
#define FREE_SEAT '.'
#define TAKEN_SEAT 'X'
#define DAY_COUNT 7
#define TABLE_SIZE 10
#define MOVE_OK 0
#define MOVE_REJECTED 1

/* Tic-tac-toe */
static void clear_board(char board[const][SIDE])
{
    for (size_t row = 0; row < SIDE; row++) {
        for (size_t column = 0; column < SIDE; column++) {
            board[row][column] = EMPTY_SQUARE;
        }
    }
}

static int place_mark(char board[const][SIDE], const size_t row,
                      const size_t column, const char mark)
{
    if (row >= SIDE || column >= SIDE || board[row][column] != EMPTY_SQUARE) {
        return MOVE_REJECTED;
    }
    board[row][column] = mark;
    return MOVE_OK;
}

static void print_board(const char board[const][SIDE])
{
    for (size_t row = 0; row < SIDE; row++) {
        printf(" %c | %c | %c\n", board[row][0], board[row][1], board[row][2]);
        if (row + 1 < SIDE) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

static int has_winner(const char board[const][SIDE], const char mark)
{
    for (size_t i = 0; i < SIDE; i++) {
        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) {
            return 1;                                   /* a row */
        }
        if (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark) {
            return 1;                                   /* a column */
        }
    }
    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) {
        return 1;
    }
    return board[0][2] == mark && board[1][1] == mark && board[2][0] == mark;
}

/* Row and column totals. Rows walk memory in order (fast). Columns jump a
   whole row each step (slower on a big grid). */
static void sum_rows(const size_t rows, const size_t columns,
                     const int grid[rows][columns], int totals[const])
{
    for (size_t row = 0; row < rows; row++) {
        totals[row] = 0;
        for (size_t column = 0; column < columns; column++) {
            totals[row] += grid[row][column];
        }
    }
}

static void sum_columns(const size_t rows, const size_t columns,
                        const int grid[rows][columns], int totals[const])
{
    for (size_t column = 0; column < columns; column++) {
        totals[column] = 0;
    }
    for (size_t row = 0; row < rows; row++) {          /* row on the outside */
        for (size_t column = 0; column < columns; column++) {
            totals[column] += grid[row][column];
        }
    }
}

static void transpose(const size_t rows, const size_t columns,
                      const int input[rows][columns], int output[columns][rows])
{
    for (size_t row = 0; row < rows; row++) {
        for (size_t column = 0; column < columns; column++) {
            output[column][row] = input[row][column];
        }
    }
}

/* Results come back through slips. Returns 1 if a free seat was found. */
static int find_seat(const char hall[const][SEATS_PER_ROW], size_t *const row,
                     size_t *const seat)
{
    for (size_t r = 0; r < ROWS; r++) {
        for (size_t s = 0; s < SEATS_PER_ROW; s++) {
            if (hall[r][s] == FREE_SEAT) {
                *row = r;
                *seat = s;
                return 1;
            }
        }
    }
    return 0;
}

static size_t count_free(const char hall[const][SEATS_PER_ROW])
{
    size_t free_seats = 0;

    for (size_t r = 0; r < ROWS; r++) {
        for (size_t s = 0; s < SEATS_PER_ROW; s++) {
            if (hall[r][s] == FREE_SEAT) {
                free_seats++;
            }
        }
    }
    return free_seats;
}

/* The result is a slip to a plaque: const char *. */
static const char *longest_name(const size_t count, const char *const names[const])
{
    const char *longest = names[0];

    for (size_t i = 1; i < count; i++) {
        if (strlen(names[i]) > strlen(longest)) {
            longest = names[i];
        }
    }
    return longest;
}

static int by_alphabet(const char *const left, const char *const right)
{
    return strcmp(left, right);
}

static int by_length(const char *const left, const char *const right)
{
    const size_t left_length = strlen(left);
    const size_t right_length = strlen(right);

    return (left_length > right_length) - (left_length < right_length);
}

static void sort_names(const size_t count, const char *names[const],
                       int (*const compare)(const char *, const char *))
{
    for (size_t pass = 0; pass + 1 < count; pass++) {
        for (size_t i = 0; i + 1 < count - pass; i++) {
            if (compare(names[i], names[i + 1]) > 0) {
                const char *const spare = names[i];

                names[i] = names[i + 1];
                names[i + 1] = spare;
            }
        }
    }
}

int main(void)
{
    char board[SIDE][SIDE];

    clear_board(board);
    place_mark(board, 1, 1, 'X');
    print_board(board);
    place_mark(board, 0, 0, 'O');
    print_board(board);
    printf("taken square: %d, off the board: %d\n", place_mark(board, 1, 1, 'O'),
           place_mark(board, 3, 0, 'O'));
    place_mark(board, 0, 2, 'X');
    place_mark(board, 2, 0, 'X');
    print_board(board);
    printf("X wins: %d, O wins: %d\n\n", has_winner(board, 'X'), has_winner(board, 'O'));

    const int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int row_totals[2];
    int column_totals[3];
    int flipped[3][2];

    sum_rows(2, 3, grid, row_totals);
    sum_columns(2, 3, grid, column_totals);
    transpose(2, 3, grid, flipped);
    printf("row totals %d %d, column totals %d %d %d\n", row_totals[0],
           row_totals[1], column_totals[0], column_totals[1], column_totals[2]);
    printf("transposed: %d %d / %d %d / %d %d\n", flipped[0][0], flipped[0][1],
           flipped[1][0], flipped[1][1], flipped[2][0], flipped[2][1]);

    char hall[ROWS][SEATS_PER_ROW];
    memset(hall, FREE_SEAT, sizeof hall);
    hall[0][0] = TAKEN_SEAT;
    size_t row = 0;
    size_t seat = 0;
    if (find_seat(hall, &row, &seat)) {
        printf("first free seat: row %zu, seat %zu\n", row, seat);
    }
    printf("free seats: %zu of %d\n", count_free(hall), ROWS * SEATS_PER_ROW);
    memset(hall, TAKEN_SEAT, sizeof hall);
    printf("full hall has a free seat: %d\n", find_seat(hall, &row, &seat));

    const char *days[DAY_COUNT] = {"Monday", "Tuesday", "Wednesday", "Thursday",
                                   "Friday", "Saturday", "Sunday"};
    sort_names(DAY_COUNT, days, by_alphabet);
    for (size_t i = 0; i < DAY_COUNT; i++) {
        printf("%s ", days[i]);
    }
    printf("\n");
    sort_names(DAY_COUNT, days, by_length);
    for (size_t i = 0; i < DAY_COUNT; i++) {
        printf("%s ", days[i]);
    }
    printf("\nlongest: %s\n", longest_name(DAY_COUNT, days));

    int table[TABLE_SIZE][TABLE_SIZE];

    for (int r = 0; r < TABLE_SIZE; r++) {
        for (int c = 0; c < TABLE_SIZE; c++) {
            table[r][c] = (r + 1) * (c + 1);
        }
    }
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < TABLE_SIZE; c++) {
            printf("%4d", table[r][c]);
        }
        printf("\n");
    }
    return 0;
}
