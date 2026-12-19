/*

Dynamic array header

smegasberla~

*/

#include <stddef.h>
#include <stdio.h>
#include <sys/types.h>

typedef struct DynArray {
    
    void *items;
    size_t capacity;
    size_t count;
    size_t element_size;
    
} DynArray;

DynArray *dyn_array_new(size_t elements_size);

void dyn_array_push(DynArray *arr, void *item);

void *dyn_array_get(DynArray *arr, size_t index);

void dyn_array_remove(DynArray *arr, size_t index);

void dyn_array_free(DynArray *arr);

