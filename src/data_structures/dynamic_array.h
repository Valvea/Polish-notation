#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stddef.h>

#include "../math_operations/math_tokens.h"

typedef struct {
    MathToken *elements;
    size_t count;
    size_t capacity;
} TokenArray;

int is_array_empty(const TokenArray *array);
int initialize_array(TokenArray *array, size_t initial_capacity);
int clear_array(TokenArray *array);
void free_array(TokenArray *array);

int append_to_array(TokenArray *array, const MathToken token);
MathToken remove_last_element(TokenArray *array);

MathToken get_last_element(const TokenArray *array);

#endif