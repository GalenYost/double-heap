#include "heap.h"
#include "input.h"
#include "types.h"

#ifdef TEST_MODE
#include "tests.h"
#endif

void exit_fn(void *env) { exit(0); }
void add_fn(void *env) {
    MinHeap *heap = (MinHeap *)env;

    printf("Value to add: ");
    DataValue val = readInputAndCastValue(INT);
    if (!val.i) {
        log_error("Reading input failed");
        return;
    }

    MinHeap_push(heap, val.i);
}
void pop_fn(void *env) {
    MinHeap *heap = (MinHeap *)env;
    int val = MinHeap_pop(heap);
    log_info("Root element '%d'", val);
}
void remove_fn(void *env) {
    MinHeap *heap = (MinHeap *)env;

    printf("Index: ");
    DataValue val = readInputAndCastValue(INT);
    if (!val.i) {
        log_error("Reading input failed");
        return;
    }

    MinHeap_remove(heap, val.i);
}
void display_fn(void *env) {
    MinHeap *heap = (MinHeap *)env;
    MinHeap_display_tree(heap);
}

int main(void) {
#ifdef TEST_MODE
    run_tests();
#endif
#ifndef TEST_MODE
    MinHeap heap;
    MinHeap_init(&heap, 1);

    Callback exit_cb = {.func = exit_fn};
    Callback add_cb = {.func = add_fn, .env = &heap};
    Callback pop_cb = {.func = pop_fn, .env = &heap};
    Callback remove_cb = {.func = remove_fn, .env = &heap};
    Callback display_cb = {.func = display_fn, .env = &heap};

    InputBufValue *exit_val =
        bufValue_init("e", STR, (DataValue){.s = "exit"}, exit_cb);
    InputBufValue *add_val =
        bufValue_init("a", STR, (DataValue){.s = "add"}, add_cb);
    InputBufValue *pop_val =
        bufValue_init("p", STR, (DataValue){.s = "pop root"}, pop_cb);
    InputBufValue *remove_val =
        bufValue_init("r", STR, (DataValue){.s = "remove"}, remove_cb);
    InputBufValue *display_val =
        bufValue_init("d", STR, (DataValue){.s = "display"}, display_cb);

    InputBuffer *ib = InputBuffer_init("Choice: ", "Options:\n");
    InputBuffer_bind(ib, exit_val);
    InputBuffer_bind(ib, add_val);
    InputBuffer_bind(ib, pop_val);
    InputBuffer_bind(ib, remove_val);
    InputBuffer_bind(ib, display_val);

    while (true) {
        InputBuffer_displayOptions(ib);
        InputBuffer_triggerInputEvent(ib);
    }
#endif
    return 0;
}
