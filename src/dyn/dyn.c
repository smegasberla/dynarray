#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include "dyn.h"

DynArray *dyn_array_new(size_t elements_size) {
    
    DynArray *arr = malloc(sizeof(DynArray));
    if (arr == NULL) {
        
        return NULL;
        
    }
    arr->capacity = 64;
    arr->items = NULL;
    arr->count = 0;
    arr->element_size = elements_size;
    
    return arr;
    
}

void dyn_array_push(DynArray *arr, void *item) {
    if (!arr || !item) {
        return;
    }

    if (arr->items == NULL || arr->count >= arr->capacity) {
        size_t new_capacity = (arr->capacity == 0) ? 64 : arr->capacity * 2;
        void *resized = realloc(arr->items, new_capacity * arr->element_size);
        if (!resized) {
            return;
        }
        arr->items = resized;
        arr->capacity = new_capacity;
    }

    memcpy((char *)arr->items + (arr->count * arr->element_size), item, arr->element_size);
    arr->count++;
}

void *dyn_array_get(DynArray *arr, size_t index) {
    
    if (index >= arr->count) {
        
        fprintf(stderr,"Dynamic array error: Out of bounds\n");
        return NULL;
        
    }
    
    void *elem = (char *)arr->items + index * arr->element_size;
    
    return elem;
    
}

void dyn_array_remove(DynArray *arr, size_t index) {
    
    if (index >= arr->count) {
        
        fprintf(stderr,"Dynamic array error: Out of bounds\n");
        return;
        
    }
    
    void * new = memmove((char *)arr->items + index * arr->element_size, (char *)arr->items + (index + 1) * arr->element_size, (arr->count - 1 - index) * arr->element_size);
    if(new == NULL) {
        
        return;
        
    }
    
    arr->count -= 1;
    
}

void dyn_array_free(DynArray *arr) {
    
    arr->capacity = 0;
    arr->count = 0;
    arr->element_size = 0;
    free(arr->items);
    arr->items = NULL;
    free(arr);
    
}