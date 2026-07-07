#include <stdalign.h>
#include <stdio.h>
#include "arena.h"

typedef struct
{
    int length;
    int capacity;
    int *data;
} IntArray;

int main()
{

    Arena arena;
    arena_init(&arena, 0);

    IntArray *arr = (IntArray *)arena_alloc(&arena, sizeof(IntArray), alignof(IntArray));
    arr->capacity = 100;
    arr->length = 0;
    arr->data = (int *)arena_alloc(&arena, sizeof(int) * arr->capacity, alignof(int));

    for (int i = 0; i < arr->capacity; i++)
    {
        arr->data[i] = i * i;
        arr->length += 1;
    }

    for (int i = 0; i < arr->length; i++)
    {
        printf("IntArr[%d] = %d\n", i, arr->data[i]);
    }

    arena_deinit(&arena);

    return 0;
}
