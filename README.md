# Arena

A fast, zero-dependency **linear (bump) arena allocator** for C.

Arena allocates memory from a single contiguous block. Individual allocations
are served by bumping an internal offset forward — no per-object `free()`, no
bookkeeping overhead, and no fragmentation. The entire arena is released at
once with a single call.

This makes it ideal for workloads where many allocations share the same
lifetime:

- Per-frame data in games and real-time applications
- Temporary buffers in compilers, parsers, and serializers
- Batch processing and scratch-space management

## Features

- **Bump-pointer allocation** — O(1) per allocation, trivially fast.
- **Aligned allocations** — honours any power-of-two alignment.
- **Single deallocation** — `arena_deinit()` frees everything in one shot.
- **Configurable capacity** — default 64 MiB; pass a custom size to `arena_init()`.
- **No external dependencies** — only the C standard library.
- **C23** — compiled with GCC and the C23 standard.

## Project Structure

```
arena/
├── includes/
│   └── arena.h          Public API header
├── src/
│   └── arena.c          Implementation
├── examples/
│   └── example.c         Usage demo
├── test/                (reserved for unit tests)
├── .clang-format         ClangFormat style
├── .clangd               Clangd configuration
└── README.md
```

## Build

Requires GCC (or any C23-compatible compiler). The `includes/` directory is
the include path.

```sh
gcc examples/example.c src/arena.c -Iincludes -std=c23 -o arena
```

## Quick Start

```c
#include <stdalign.h>
#include <stdio.h>
#include "arena.h"

typedef struct {
    int  length;
    int  capacity;
    int *data;
} IntArray;

int main(void)
{
    Arena arena;
    arena_init(&arena, 0);  // 0 → default 64 MiB

    IntArray *arr = arena_alloc(&arena, sizeof(IntArray), alignof(IntArray));
    arr->capacity = 100;
    arr->length   = 0;
    arr->data     = arena_alloc(&arena, sizeof(int) * arr->capacity, alignof(int));

    for (int i = 0; i < arr->capacity; i++) {
        arr->data[i] = i * i;
        arr->length++;
    }

    for (int i = 0; i < arr->length; i++)
        printf("IntArr[%d] = %d\n", i, arr->data[i]);

    arena_deinit(&arena);  // single call frees everything
    return 0;
}
```

## API Reference

### `void arena_init(Arena *arena, size_t capacity)`

Initialises an arena with the given `capacity` (in bytes). If `capacity` is
`0`, the default of **64 MiB** (67 108 864 bytes) is used. The backing buffer
is obtained via `malloc()`.

### `void *arena_alloc(Arena *arena, int size, int align)`

Allocates `size` bytes with `align`-byte alignment from the arena. Returns a
pointer to the memory, or `NULL` if the arena is exhausted.

- `align` must be a power of two (e.g. 4, 8, 16).
- The returned memory is **not** zero-initialised.
- Individual allocations **cannot** be freed — only the entire arena.

### `void arena_deinit(Arena *arena)`

Releases all memory owned by the arena. After this call the `Arena` struct is
left in an undefined state; do not use any pointers obtained from it.

## How It Works

```
┌────────────────────── Arena buffer (capacity bytes) ──────────────────────┐
│                                                                           │
│  ▼ offset                                                                 │
│  ┌──────────┬──────────────┬──────────────────────────────────────────────┐
│  │ alloc #1 │  alloc #2    │                 free space                   │
│  └──────────┴──────────────┴──────────────────────────────────────────────┘
│              ▲ padding to satisfy alignment                               │
└───────────────────────────────────────────────────────────────────────────┘
```

Each `arena_alloc()` call:

1. Aligns `offset` up to the next multiple of the requested alignment.
2. Checks that `offset + size` fits within `capacity`.
3. Returns a pointer into the buffer at the old offset and bumps `offset` forward.

No bookkeeping is stored per allocation — hence the name "bump allocator".

## License

This project is provided as-is. Feel free to use it for any purpose.
