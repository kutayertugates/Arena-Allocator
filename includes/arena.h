/*
 * arena.h — A simple linear (bump) arena allocator for C.
 *
 * An arena allocates memory in a single contiguous block. All allocations
 * are served by bumping an offset pointer forward; individual allocations
 * cannot be freed. The entire arena is released at once via `arena_deinit()`.
 *
 * This makes arena allocators extremely fast and well-suited for
 * short-lived, group-allocated data such as:
 *   - per-frame data in games
 *   - temporary buffers in compilers / parsers
 *   - batch processing where all allocations share the same lifetime
 *
 * Usage
 * -----
 *   Arena arena;
 *   arena_init(&arena, 0);                   // 0 = use default capacity (64 MiB)
 *
 *   Foo *f = arena_alloc(&arena, sizeof(Foo), alignof(Foo));
 *   // ... use `f` ...
 *
 *   arena_deinit(&arena);                    // frees everything at once
 */

#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>  /* size_t */

/*
 * Arena — a linear (bump) allocator backed by a single `malloc()`'d block.
 *
 * Fields
 * ------
 *   data     — raw backing buffer (allocated once in `arena_init()`).
 *   capacity — total size in bytes of the backing buffer.
 *   offset   — next free byte; grows monotonically with each allocation.
 */
typedef struct
{
    size_t offset;
    size_t capacity;
    char  *data;
} Arena;

/*
 * Initialize an arena with the given capacity.
 *
 * If `_capacity == 0`, a default of 64 MiB (67_108_864 bytes) is used.
 * The backing buffer is allocated via `malloc()` and must be freed
 * by the caller via `arena_deinit()`.
 *
 * Parameters
 * ----------
 *   _arena    — pointer to an uninitialized Arena struct.
 *   _capacity — desired arena size in bytes; 0 selects the default.
 *
 * Post-conditions
 * ---------------
 *   _arena->data     points to the allocated buffer.
 *   _arena->capacity  is set to the actual capacity.
 *   _arena->offset    is set to 0.
 */
void arena_init(Arena *_arena, size_t _capacity);

/*
 * Allocate `_size` bytes with `_align`-byte alignment from the arena.
 *
 * Performs pointer-bump allocation: the internal offset is first aligned
 * up to the nearest multiple of `_align`, then advanced by `_size`.
 *
 * Parameters
 * ----------
 *   _arena — pointer to an initialized Arena.
 *   _size  — number of bytes to allocate (must be >= 0).
 *   _align — alignment requirement (must be a power of two, e.g. 4, 8, 16).
 *
 * Returns
 * -------
 *   A pointer to the allocated (and correctly aligned) memory block,
 *   or `NULL` if the arena is out of space.
 *
 * Note
 * ----
 *   The returned memory is **not** zero-initialized.
 */
void *arena_alloc(Arena *_arena, int _size, int _align);

/*
 * Release all memory owned by the arena.
 *
 * Frees the internal backing buffer and leaves the Arena struct in an
 * undefined state. Call this only once per arena, after all allocations
 * obtained from it are no longer needed.
 *
 * Parameters
 * ----------
 *   _arena — pointer to an initialized Arena.
 */
void arena_deinit(Arena *_arena);

#endif /* ARENA_H */
