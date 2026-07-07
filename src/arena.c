/*
 * arena.c — Implementation of the linear (bump) arena allocator.
 */

#include "arena.h"

#include <stdlib.h> /* malloc, free */

/* ------------------------------------------------------------------ */

void arena_init(Arena *_arena, size_t _capacity)
{
    /* Fall back to the default 64 MiB when the caller passes 0. */
    if (_capacity == 0)
        _capacity = 1024 * 1024 * 64;

    _arena->capacity = _capacity;
    _arena->offset = 0;
    _arena->data = malloc(_capacity);
}

/* ------------------------------------------------------------------ */

void *arena_alloc(Arena *_arena, int _size, int _align)
{
    /*
     * Align the current offset up to the next multiple of `_align`.
     *
     *    padding = (align - (offset % align)) % align
     *
     *  - offset % align        → how far past the last aligned boundary we are.
     *  - align - (offset % …)  → bytes needed to reach the next boundary.
     *  - outer % align         → handles the case where we are already aligned
     *                            (e.g. 8 % 8 = 0 → no padding added).
     */
    _arena->offset += (_align - (_arena->offset % _align)) % _align;

    /* Not enough room — fail gracefully. */
    if (_arena->offset + _size >= _arena->capacity)
        return NULL;

    /* Remember the current position, then bump past the allocation. */
    void *temp = (void *)(_arena->data + _arena->offset);
    _arena->offset += _size;

    return temp;
}

/* ------------------------------------------------------------------ */

void arena_deinit(Arena *_arena)
{
    free(_arena->data);
}
