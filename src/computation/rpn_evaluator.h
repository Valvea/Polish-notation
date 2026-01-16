#ifndef RPN_EVALUATOR_H
#define RPN_EVALUATOR_H

#include "../data_structures/dynamic_array.h"

typedef struct {
    double x_coordinate;
    double y_coordinate;
} GraphPoint;

double evaluate_reverse_polish_notation(const TokenArray *rpn_expression, double variable_value);
int compute_graph_points(const TokenArray *rpn_expression, double step_size, GraphPoint **points_array,
                         int *point_count);

#endif