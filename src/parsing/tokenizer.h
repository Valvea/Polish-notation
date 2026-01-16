#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "../data_structures/dynamic_array.h"

int tokenize_expression(char *input_expression, TokenArray *output_tokens);

int is_whitespace(char c);
int is_digit_char(char c);
int is_lowercase(char c);
int is_uppercase(char c);
int is_decimal_point(char c);
int is_left_parenthesis(char c);
int is_right_parenthesis(char c);
int is_operator_char(char c);
char to_lowercase(char c);

#endif