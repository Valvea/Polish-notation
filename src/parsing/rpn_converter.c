#include "rpn_converter.h"

#include "../math_operations/math_tokens.h"

int convert_to_reverse_polish_notation(const TokenArray *input_tokens, TokenArray *output_rpn) {
    if (!input_tokens || !output_rpn) return 0;

    if (!initialize_array(output_rpn, input_tokens->count)) {
        free_array(output_rpn);
        return 0;
    }

    TokenArray operator_stack;
    if (!initialize_array(&operator_stack, input_tokens->count)) {
        free_array(output_rpn);
        return 0;
    }

    int conversion_success = 1;

    for (size_t i = 0; i < input_tokens->count && conversion_success; i++) {
        MathToken token = input_tokens->elements[i];

        switch (token.type) {
            case TOKEN_NUMBER:
            case TOKEN_VARIABLE:
                if (!append_to_array(output_rpn, token)) {
                    conversion_success = 0;
                }
                break;

            case TOKEN_FUNCTION:
            case TOKEN_LEFT_PAREN:
                if (!append_to_array(&operator_stack, token)) {
                    conversion_success = 0;
                }
                break;

            case TOKEN_RIGHT_PAREN:
                while (conversion_success && !is_array_empty(&operator_stack) &&
                       get_last_element(&operator_stack).type != TOKEN_LEFT_PAREN) {
                    if (!append_to_array(output_rpn, remove_last_element(&operator_stack))) {
                        conversion_success = 0;
                    }
                }

                if (!conversion_success || is_array_empty(&operator_stack)) {
                    conversion_success = 0;
                    break;
                }

                remove_last_element(&operator_stack);  // Remove left parenthesis

                if (!is_array_empty(&operator_stack) &&
                    get_last_element(&operator_stack).type == TOKEN_FUNCTION) {
                    if (!append_to_array(output_rpn, remove_last_element(&operator_stack))) {
                        conversion_success = 0;
                    }
                }
                break;

            case TOKEN_OPERATOR:
                while (conversion_success && !is_array_empty(&operator_stack)) {
                    MathToken top_token = get_last_element(&operator_stack);
                    if (top_token.type == TOKEN_OPERATOR &&
                        ((get_operator_precedence(token.data.operator_type) <
                          get_operator_precedence(top_token.data.operator_type)) ||
                         (get_operator_precedence(token.data.operator_type) ==
                              get_operator_precedence(top_token.data.operator_type) &&
                          !is_operator_right_associative(token.data.operator_type)))) {
                        if (!append_to_array(output_rpn, remove_last_element(&operator_stack))) {
                            conversion_success = 0;
                        }
                    } else {
                        break;
                    }
                }

                if (conversion_success && !append_to_array(&operator_stack, token)) {
                    conversion_success = 0;
                }

                break;
            default:
                conversion_success = 0;
                break;
        }
    }

    while (conversion_success && !is_array_empty(&operator_stack)) {
        if (!append_to_array(output_rpn, remove_last_element(&operator_stack))) {
            conversion_success = 0;
        }
    }

    free_array(&operator_stack);

    if (!conversion_success) {
        free_array(output_rpn);
        return 0;
    }

    return 1;
}