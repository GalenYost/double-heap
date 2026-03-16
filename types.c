#include "types.h"

Pair *Pair_init(const char *key, DataType type, DataValue value) {
    Pair *pair = calloc(1, sizeof(Pair));
    if (!pair) {
        log_error("Fail allocating memory for pair");
        return NULL;
    }

    pair->key = key;
    pair->data.type = type;
    pair->data.value = value;

    return pair;
}

void Pair_destroy(Pair *pair) { free(pair); }
