#include "rpn_evaluator.h"

#include <math.h>
#include <stdlib.h>

#include "../math_operations/math_tokens.h"

double evaluate_reverse_polish_notation(const TokenArray *rpn_expression, double variable_value) {
    if (!rpn_expression || is_array_empty(rpn_expression)) return NAN;

    TokenArray evaluation_stack;
    if (!initialize_array(&evaluation_stack, rpn_expression->count)) {
        return NAN;
    }

    double final_result = NAN;
    int evaluation_success = 1;

    for (size_t i = 0; i < rpn_expression->count && evaluation_success; i++) {
        MathToken token = rpn_expression->elements[i];

        switch (token.type) {
            case TOKEN_NUMBER:
                if (!append_to_array(&evaluation_stack, token)) {
                    evaluation_success = 0;
                }
                break;

            case TOKEN_VARIABLE: {
                MathToken number_token = {TOKEN_NUMBER, token.position, {.number_value = variable_value}};
                if (!append_to_array(&evaluation_stack, number_token)) {
                    evaluation_success = 0;
                }
                break;
            }

            case TOKEN_OPERATOR: {
                if (is_array_empty(&evaluation_stack)) {
                    evaluation_success = 0;
                    break;
                }

                double right_value = remove_last_element(&evaluation_stack).data.number_value;
                double left_value = 0;

                if (get_operator_arity(token.data.operator_type) == 2) {
                    if (is_array_empty(&evaluation_stack)) {
                        evaluation_success = 0;
                        break;
                    }
                    left_value = remove_last_element(&evaluation_stack).data.number_value;
                }

                double result = apply_operator(token.data.operator_type, left_value, right_value);

                MathToken result_token = {TOKEN_NUMBER, token.position, {.number_value = result}};
                if (!append_to_array(&evaluation_stack, result_token)) {
                    evaluation_success = 0;
                }
                break;
            }

            case TOKEN_FUNCTION: {
                if (is_array_empty(&evaluation_stack)) {
                    evaluation_success = 0;
                    break;
                }

                double argument = remove_last_element(&evaluation_stack).data.number_value;
                double result = apply_function(token.data.function_type, argument);

                if (isnan(result)) {
                    result = -2.0;
                }
                MathToken result_token = {TOKEN_NUMBER, token.position, {.number_value = result}};
                if (!append_to_array(&evaluation_stack, result_token)) {
                    evaluation_success = 0;
                }
                break;
            }

            default:
                evaluation_success = 0;
                break;
        }
    }

    if (evaluation_success && !is_array_empty(&evaluation_stack) && evaluation_stack.count == 1) {
        final_result = remove_last_element(&evaluation_stack).data.number_value;
    }
    free_array(&evaluation_stack);
    return final_result;
}

int compute_graph_points(const TokenArray *rpn_expression, double step_size, GraphPoint **points_array,
                         int *point_count) {
    if (!rpn_expression || !points_array || !point_count || step_size <= 0) return 0;

    int total_points = 80;

    GraphPoint *computed_points;
    computed_points = malloc(total_points * sizeof(GraphPoint));
    if (!computed_points) {
        free(computed_points);
        return 0;
    }

    int valid_points = 0;
    for (int i = 0; i < total_points; i++) {
        double x = i * step_size;
        double y = evaluate_reverse_polish_notation(rpn_expression, x);

        if (!isnan(y) && !isinf(y)) {
            computed_points[valid_points].x_coordinate = x;
            computed_points[valid_points].y_coordinate = y;
            valid_points++;
        }
    }

    *points_array = computed_points;
    *point_count = valid_points;
    return 1;
}