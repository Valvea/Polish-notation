#ifndef MATH_TOKENS_H
#define MATH_TOKENS_H

typedef enum {
    TOKEN_NUMBER,
    TOKEN_VARIABLE,
    TOKEN_OPERATOR,
    TOKEN_FUNCTION,
    TOKEN_LEFT_PAREN,
    TOKEN_RIGHT_PAREN
} TokenType;

typedef enum {
    OPERATOR_ADD,
    OPERATOR_SUBTRACT,
    OPERATOR_MULTIPLY,
    OPERATOR_DIVIDE,
    OPERATOR_UNARY_MINUS
} OperatorType;

typedef enum {
    FUNCTION_SINE,
    FUNCTION_COSINE,
    FUNCTION_TANGENT,
    FUNCTION_COTANGENT,
    FUNCTION_SQUARE_ROOT,
    FUNCTION_LOGARITHM
} FunctionType;

typedef struct {
    TokenType type;
    int position;
    union {
        double number_value;
        OperatorType operator_type;
        FunctionType function_type;
    } data;
} MathToken;

int get_operator_precedence(OperatorType operator);
int is_operator_right_associative(OperatorType operator);
int get_operator_arity(OperatorType operator);

double apply_operator(OperatorType operator, double left_operand, double right_operand);
double apply_function(FunctionType function, double argument);

int identify_function_by_name(const char *name_start, int name_length, FunctionType *function_type);

#endif