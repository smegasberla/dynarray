# DynArray

A generic, type-agnostic dynamic array implementation in C, built from scratch to understand manual memory management and pointer arithmetic at a low level.

## Overview

C has no built-in generics, so this array works with any type by storing raw bytes and tracking the size of one element explicitly, rather than being tied to a single concrete type.

## Features

- Stores any type via an explicit `element_size`, with no dependency on `void*` pointers to the actual data
- Grows by doubling capacity, giving amortized O(1) insertion instead of O(n) per resize
- Bounds-checked access on `get` and `remove`
- `remove` shifts subsequent elements left using `memmove`, correctly handling overlapping memory
- Proper ownership handling — no dangling pointers after `realloc`, no invalid or double frees

## API

```c
DynArray *dyn_array_new(size_t element_size);
void      dyn_array_push(DynArray *arr, void *item);
void     *dyn_array_get(DynArray *arr, size_t index);
void      dyn_array_remove(DynArray *arr, size_t index);
void      dyn_array_free(DynArray *arr);
```

## How it works

The array stores a `void*` buffer along with `count` (elements currently stored), `capacity` (elements the buffer can hold before resizing), and `element_size` (bytes per element, fixed for the array's lifetime).

- `push` grows the buffer via `realloc` when full, doubling capacity, then copies the new element in with `memcpy` at the correct byte offset (`count * element_size`).
- `get` bounds-checks the index against `count` and returns a pointer directly into the buffer at the matching offset.
- `remove` bounds-checks the index, then uses `memmove` to shift all elements after it one position left, closing the gap, before decrementing `count`.
- `free` releases the internal buffer and resets the struct's fields; it does not free the `DynArray` struct itself, since callers may hold it on the stack rather than the heap.

## Building

```bash
make        # builds bin/app
make run    # builds and runs it
make clean  # removes build/ and bin/
```

## Status

Functional and tested. Built as a learning exercise in manual memory management, pointer arithmetic, and growable data structure design — not intended for production use.