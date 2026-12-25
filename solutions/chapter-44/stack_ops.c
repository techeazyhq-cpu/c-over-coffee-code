#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_CAPACITY 8
#define STACK_FILE_NAME "stack_ops_demo.bin"

/* One shape for every storage: the first argument is the storage itself. */
struct stack_ops {
    bool (*push)(void *storage, int value);
    bool (*pop)(void *storage, int *value);
};

struct array_stack {
    int items[ARRAY_CAPACITY];
    size_t count;
};

static bool array_push(void *const storage, const int value)
{
    struct array_stack *const stack = storage;

    if (stack->count == ARRAY_CAPACITY) {
        return false;
    }
    stack->items[stack->count++] = value;
    return true;
}

static bool array_pop(void *const storage, int *const value)
{
    struct array_stack *const stack = storage;

    if (stack->count == 0) {
        return false;
    }
    *value = stack->items[--stack->count];
    return true;
}

/* The file keeps the ints one after another; count says how many are in use. */
struct file_stack {
    FILE *file;
    size_t count;
};

static bool file_push(void *const storage, const int value)
{
    struct file_stack *const stack = storage;
    const long position = (long)(stack->count * sizeof value);

    if (fseek(stack->file, position, SEEK_SET) != 0
        || fwrite(&value, sizeof value, 1, stack->file) != 1) {
        return false;
    }
    stack->count++;
    return true;
}

static bool file_pop(void *const storage, int *const value)
{
    struct file_stack *const stack = storage;

    if (stack->count == 0) {
        return false;
    }
    const long position = (long)((stack->count - 1) * sizeof *value);

    if (fseek(stack->file, position, SEEK_SET) != 0
        || fread(value, sizeof *value, 1, stack->file) != 1) {
        return false;
    }
    stack->count--;
    return true;
}

static const struct stack_ops array_ops = { array_push, array_pop };
static const struct stack_ops file_ops = { file_push, file_pop };

/* Works with either storage: it only knows the operations. */
static void demo(const struct stack_ops *const ops, void *const storage)
{
    for (int value = 10; value <= 30; value += 10) {
        ops->push(storage, value);
    }
    int popped = 0;

    while (ops->pop(storage, &popped)) {
        printf("popped %d\n", popped);
    }
    printf("pop on empty stack succeeds: %d\n", ops->pop(storage, &popped));
}

int main(void)
{
    struct array_stack array_storage = { .count = 0 };

    puts("array storage:");
    demo(&array_ops, &array_storage);

    struct file_stack file_storage = { fopen(STACK_FILE_NAME, "w+b"), 0 };

    if (file_storage.file == NULL) {
        perror(STACK_FILE_NAME);
        return EXIT_FAILURE;
    }
    puts("file storage:");
    demo(&file_ops, &file_storage);
    fclose(file_storage.file);
    remove(STACK_FILE_NAME);
    return EXIT_SUCCESS;
}
