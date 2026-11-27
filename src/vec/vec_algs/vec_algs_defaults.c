///
/// @file: vec_algs.c
/// @description: Contains defaults for functions intended to be passed to other
///     vec_algs functions as function pointers.
///
/// @date: 2026-01-07
/// @author: Moritz Pirer
///

#include "../../../inc/vec/vec_algs.h"


bool vec_natural_condition_u64(const void *element, const void *data) {
    return (*(size_t*) element == *(size_t*) data);
}

bool vec_natural_condition_32(const void* element, const void* data) {
    return (*(int*) element == *(int*) data);
}

int vec_natural_ordering_u64(const void *a, const void *b) {
    size_t a_value = *(size_t*) a;
    size_t b_value = *(size_t*) b;
    if (a_value == b_value) {
        return 0;
    }

    return a_value < b_value? -1 : 1;
}


int vec_natural_ordering_32(const void* a, const void* b) {
    return (*(int*) a - *(int*) b);
}
