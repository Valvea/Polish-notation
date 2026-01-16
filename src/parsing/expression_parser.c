#include "expression_parser.h"

#include "rpn_converter.h"
#include "tokenizer.h"

int parse_mathematical_expression(char *expression, TokenArray *output_tokens) {
    return tokenize_expression(expression, output_tokens);
}

int convert_expression_to_rpn(const TokenArray *tokens, TokenArray *output_rpn) {
    return convert_to_reverse_polish_notation(tokens, output_rpn);
}