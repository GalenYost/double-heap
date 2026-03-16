#include "heap.h"
#include "array.h"

DEFINE_ARRAY_TYPE(int, IntArray);

static void siftUp(MinHeap *heap, unsigned index) {
    int *arr = heap->data.data;
    while (index > 0) {
        unsigned parent = (index - 1) / 2;
        if (arr[index] < arr[parent]) {
            int temp = arr[index];
            arr[index] = arr[parent];
            arr[parent] = temp;

            index = parent;
        } else {
            break;
        }
    }
}

static void siftDown(MinHeap *heap, unsigned index) {
    int *arr = heap->data.data;
    unsigned size = heap->data.size;

    while (1) {
        unsigned left = 2 * index + 1;
        unsigned right = 2 * index + 2;
        unsigned smallest = index;

        if (left < size && arr[left] < arr[smallest]) { smallest = left; }
        if (right < size && arr[right] < arr[smallest]) { smallest = right; }

        if (smallest == index) { break; }

        int temp = arr[index];
        arr[index] = arr[smallest];
        arr[smallest] = temp;

        index = smallest;
    }
}

void MinHeap_init(MinHeap *heap, size_t cap) {
    IntArray_init(&heap->data, cap);
}
void MinHeap_destroy(MinHeap *heap) { IntArray_destroy(&heap->data); }

void MinHeap_push(MinHeap *heap, int value) {
    IntArray_push(&heap->data, value);
    siftUp(heap, heap->data.size - 1);
}

int MinHeap_pop(MinHeap *heap) {
    if (heap->data.size == 0) {
        log_error("heap empty");
        abort();
    }

    int root = heap->data.data[0];
    IntArray_remove_unorder(&heap->data, 0);

    if (heap->data.size > 0) { siftDown(heap, 0); }

    return root;
}

void MinHeap_remove(MinHeap *h, unsigned index) {
    if (index >= h->data.size) return;

    IntArray_remove_unorder(&h->data, index);

    if (index == h->data.size) return;

    unsigned parent = (index - 1) / 2;
    if (index > 0 && h->data.data[index] < h->data.data[parent]) {
        siftUp(h, index);
    } else {
        siftDown(h, index);
    }
}

void MinHeap_heapify(MinHeap *heap, IntArray *arr) {
    heap->data = *arr;

    if (heap->data.size > 1) {
        for (int i = (heap->data.size / 2) - 1; i >= 0; i--) {
            siftDown(heap, (unsigned)i);
        }
    }
}

static void print_tree_recursive(int *arr, int size, int index, int level) {
    if (index >= size) return;

    print_tree_recursive(arr, size, 2 * index + 2, level + 1);
    printf("%*s%d\n", level * 4, "", arr[index]);
    print_tree_recursive(arr, size, 2 * index + 1, level + 1);
}

void MinHeap_display_tree(MinHeap *heap) {
    if (heap->data.size == 0) {
        printf("(Empty Heap)\n");
        return;
    }

    printf("--- Heap Structure ---\n");
    print_tree_recursive(heap->data.data, heap->data.size, 0, 0);
    printf("----------------------\n");
}
