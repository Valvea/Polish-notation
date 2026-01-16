#ifndef EXPRESSION_PARSER_H
#define EXPRESSION_PARSER_H

#include "../data_structures/dynamic_array.h"

int parse_mathematical_expression(char *expression, TokenArray *output_tokens);
int convert_expression_to_rpn(const TokenArray *tokens, TokenArray *output_rpn);

#endif