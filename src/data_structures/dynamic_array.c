#include "dynamic_array.h"

#include <stdlib.h>

#define DEFAULT_CAPACITY 20

int is_array_empty(const TokenArray *array) { return (!array || array->count == 0); }

int initialize_array(TokenArray *array, size_t initial_capacity) {
    if (!initial_capacity) {
        array->elements = NULL;
        array->count = 0;
        array->capacity = 0;
        return 1;
    }

    MathToken *memory = malloc(initial_capacity * sizeof(MathToken));
    if (!memory) return 0;

    array->elements = memory;
    array->count = 0;
    array->capacity = initial_capacity;
    return 1;
}

int append_to_array(TokenArray *array, const MathToken token) {
    if (array->capacity == 0 || array->count == array->capacity) {
        size_t new_capacity = array->capacity ? 2 * array->capacity : DEFAULT_CAPACITY;
        MathToken *new_elements = realloc(array->elements, new_capacity * sizeof(MathToken));
        if (!new_elements) return 0;

        array->elements = new_elements;
        array->capacity = new_capacity;
    }

    array->elements[array->count++] = token;
    return 1;
}

void free_array(TokenArray *array) {
    if (array) {
        free(array->elements);
        array->elements = NULL;
        array->count = array->capacity = 0;
    }
}

MathToken remove_last_element(TokenArray *array) {
    if (!is_array_empty(array)) {
        return array->elements[--array->count];
    }

    MathToken empty_token = {0};
    return empty_token;
}

MathToken get_last_element(const TokenArray *array) {
    if (!is_array_empty(array)) {
        return array->elements[array->count - 1];
    }

    MathToken empty_token = {0};
    return empty_token;
}

int clear_array(TokenArray *array) {
    if (!array) return 0;
    array->count = 0;
    return 1;
}