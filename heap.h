#ifndef HEAP_H
#define HEAP_H

#include <array.h>
#include <stddef.h>

DECLARE_ARRAY_TYPE(int, IntArray);

typedef struct {
    IntArray data;
} MinHeap;

void MinHeap_init(MinHeap *heap, size_t cap);
void MinHeap_destroy(MinHeap *heap);

void MinHeap_push(MinHeap *heap, int value);
int MinHeap_pop(MinHeap *heap);
void MinHeap_remove(MinHeap *heap, unsigned index);

void MinHeap_heapify(MinHeap *heap, IntArray *arr);

void MinHeap_display_tree(MinHeap *heap);

#endif
