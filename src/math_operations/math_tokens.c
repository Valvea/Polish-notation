#include "math_tokens.h"

#include <math.h>
#include <string.h>

int get_operator_precedence(OperatorType operator) {
    switch (operator) {
        case OPERATOR_ADD:
            return 1;
        case OPERATOR_SUBTRACT:
            return 1;
        case OPERATOR_MULTIPLY:
            return 2;
        case OPERATOR_DIVIDE:
            return 2;
        case OPERATOR_UNARY_MINUS:
            return 3;
        default:
            return 0;
    }
}

int is_operator_right_associative(OperatorType operator) { return operator== OPERATOR_UNARY_MINUS; }

int get_operator_arity(OperatorType operator) {
    switch (operator) {
        case OPERATOR_UNARY_MINUS:
            return 1;
        case OPERATOR_ADD:
        case OPERATOR_SUBTRACT:
        case OPERATOR_MULTIPLY:
        case OPERATOR_DIVIDE:
            return 2;
        default:
            return 0;
    }
}

double apply_operator(OperatorType operator, double left_operand, double right_operand) {
    switch (operator) {
        case OPERATOR_ADD:
            return left_operand + right_operand;
        case OPERATOR_SUBTRACT:
            return left_operand - right_operand;
        case OPERATOR_MULTIPLY:
            return left_operand * right_operand;
        case OPERATOR_DIVIDE:
            return left_operand / right_operand;
        case OPERATOR_UNARY_MINUS:
            return right_operand * -1.0;
        default:
            return NAN;
    }
}

double apply_function(FunctionType function, double argument) {
    switch (function) {
        case FUNCTION_SINE:
            return sin(argument);
        case FUNCTION_COSINE:
            return cos(argument);
        case FUNCTION_TANGENT:
            return tan(argument);
        case FUNCTION_COTANGENT:
            return 1.0 / tan(argument);
        case FUNCTION_SQUARE_ROOT:
            return sqrt(argument);
        case FUNCTION_LOGARITHM:
            return log(argument);
        default:
            return NAN;
    }
}

int identify_function_by_name(const char *name_start, int name_length, FunctionType *function_type) {
    switch (name_length) {
        case 2:
            if (strncmp(name_start, "ln", 2) == 0) {
                *function_type = FUNCTION_LOGARITHM;
                return 1;
            }
            break;
        case 3:
            if (strncmp(name_start, "sin", 3) == 0) {
                *function_type = FUNCTION_SINE;
                return 1;
            }
            if (strncmp(name_start, "cos", 3) == 0) {
                *function_type = FUNCTION_COSINE;
                return 1;
            }
            if (strncmp(name_start, "tan", 3) == 0) {
                *function_type = FUNCTION_TANGENT;
                return 1;
            }
            if (strncmp(name_start, "ctg", 3) == 0) {
                *function_type = FUNCTION_COTANGENT;
                return 1;
            }
            break;
        case 4:
            if (strncmp(name_start, "sqrt", 4) == 0) {
                *function_type = FUNCTION_SQUARE_ROOT;
                return 1;
            }
            break;
    }
    return 0;
}