#include "tests.h"
#include "heap.h"

static void remove_unorder_test() {
    IntArray arr;
    IntArray_init(&arr, 1);

    IntArray_push(&arr, 10);
    IntArray_push(&arr, 20);
    IntArray_push(&arr, 30);
    IntArray_push(&arr, 100);
    IntArray_push(&arr, 1);

    IntArray_remove_unorder(&arr, 2);

    assert_inline(arr.size == 4, "wrong size", "right size");
}

void run_tests() { remove_unorder_test(); }
