#include "tokenizer.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "../math_operations/math_tokens.h"

int is_whitespace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }

int is_digit_char(char c) { return '0' <= c && c <= '9'; }

int is_lowercase(char c) { return 'a' <= c && c <= 'z'; }

int is_uppercase(char c) { return 'A' <= c && c <= 'Z'; }

int is_decimal_point(char c) { return c == '.'; }

int is_left_parenthesis(char c) { return c == '('; }

int is_right_parenthesis(char c) { return c == ')'; }

int is_operator_char(char c) { return c == '+' || c == '-' || c == '*' || c == '/'; }

char to_lowercase(char c) { return is_uppercase(c) ? (char)(c + ('a' - 'A')) : c; }

#define STATE_START 0
#define STATE_AFTER_OPERAND 1
#define STATE_AFTER_FUNCTION 2
#define STATE_AFTER_LEFT_PAREN 3
#define STATE_AFTER_OPERATOR 4

int is_unary_operator_allowed(int state) {
    return state == STATE_START || state == STATE_AFTER_LEFT_PAREN || state == STATE_AFTER_OPERATOR ||
           state == STATE_AFTER_FUNCTION;
}

int is_transition_allowed(int state, TokenType token_type, OperatorType operator_type) {
    switch (state) {
        case STATE_START:
        case STATE_AFTER_LEFT_PAREN:
        case STATE_AFTER_OPERATOR:
        case STATE_AFTER_FUNCTION:
            if (token_type == TOKEN_NUMBER || token_type == TOKEN_VARIABLE || token_type == TOKEN_FUNCTION ||
                token_type == TOKEN_LEFT_PAREN)
                return 1;
            if (token_type == TOKEN_OPERATOR && operator_type == OPERATOR_UNARY_MINUS) return 1;
            return 0;

        case STATE_AFTER_OPERAND:
            if (token_type == TOKEN_RIGHT_PAREN) return 1;
            if (token_type == TOKEN_OPERATOR && operator_type != OPERATOR_UNARY_MINUS) return 1;
            return 0;
    }
    return 0;
}

int get_next_state(TokenType token_type, OperatorType operator_type) {
    switch (token_type) {
        case TOKEN_NUMBER:
        case TOKEN_VARIABLE:
        case TOKEN_RIGHT_PAREN:
            return STATE_AFTER_OPERAND;
        case TOKEN_FUNCTION:
            return STATE_AFTER_FUNCTION;
        case TOKEN_LEFT_PAREN:
            return STATE_AFTER_LEFT_PAREN;
        case TOKEN_OPERATOR:
            return (operator_type == OPERATOR_UNARY_MINUS) ? STATE_AFTER_LEFT_PAREN : STATE_AFTER_OPERATOR;
        default:
            return STATE_START;
    }
}

int tokenize_expression(char *input_expression, TokenArray *output_tokens) {
    if (!input_expression || !output_tokens) return 0;
    clear_array(output_tokens);

    int current_state = STATE_START;
    int parenthesis_balance = 0;
    int tokens_produced = 0;

    size_t position = 0;
    while (input_expression[position] != '\0') {
        char current_char = input_expression[position];

        if (is_whitespace(current_char)) {
            position++;
            continue;
        }

        if (is_digit_char(current_char) || is_decimal_point(current_char)) {
            if (!is_transition_allowed(current_state, TOKEN_NUMBER, 0)) return 0;

            size_t start_position = position;
            int decimal_points = 0;

            if (is_decimal_point(current_char)) {
                decimal_points = 1;
                position++;
            }

            while (is_digit_char(input_expression[position]) ||
                   (is_decimal_point(input_expression[position]) && decimal_points == 0)) {
                if (is_decimal_point(input_expression[position])) decimal_points++;
                position++;
            }

            if (position == start_position ||
                (is_decimal_point(input_expression[start_position]) && position == start_position + 1)) {
                return 0;
            }

            char number_buffer[128];
            size_t length = position - start_position;
            if (length >= sizeof(number_buffer)) return 0;

            for (size_t k = 0; k < length; k++) {
                number_buffer[k] = input_expression[start_position + k];
            }
            number_buffer[length] = '\0';

            char *end_pointer = NULL;
            double value = strtod(number_buffer, &end_pointer);
            if (!end_pointer || *end_pointer != '\0') return 0;

            MathToken token = {TOKEN_NUMBER, (int)start_position, {.number_value = value}};
            if (!append_to_array(output_tokens, token)) return 0;

            tokens_produced = 1;
            current_state = get_next_state(token.type, 0);
            continue;
        }

        // обработка идентификаторов и функций
        if (is_lowercase(current_char) || is_uppercase(current_char)) {
            // преобразуем в нижний регистр
            char lower_char = to_lowercase(current_char);

            size_t start_position = position;
            while (is_lowercase(input_expression[position]) || is_uppercase(input_expression[position])) {
                input_expression[position] = to_lowercase(input_expression[position]);
                position++;
            }
            size_t length = position - start_position;

            // проверяем на 'x'
            if (length == 1 && lower_char == 'x') {
                if (!is_transition_allowed(current_state, TOKEN_VARIABLE, 0)) return 0;

                MathToken token = {TOKEN_VARIABLE, (int)start_position, {0}};
                if (!append_to_array(output_tokens, token)) return 0;

                tokens_produced = 1;
                current_state = get_next_state(token.type, 0);
                continue;
            }

            // Проверяем, является ли это функцией
            FunctionType function_type;
            if (!identify_function_by_name(&input_expression[start_position], (int)length, &function_type)) {
                return 0;
            }

            if (!is_transition_allowed(current_state, TOKEN_FUNCTION, 0)) return 0;

            MathToken token = {TOKEN_FUNCTION, (int)start_position, {.function_type = function_type}};
            if (!append_to_array(output_tokens, token)) return 0;

            tokens_produced = 1;
            current_state = get_next_state(token.type, 0);
            continue;
        }

        // обработка левой скобки
        if (is_left_parenthesis(current_char)) {
            if (!is_transition_allowed(current_state, TOKEN_LEFT_PAREN, 0)) return 0;

            parenthesis_balance++;

            MathToken token = {TOKEN_LEFT_PAREN, (int)position, {0}};
            if (!append_to_array(output_tokens, token)) return 0;

            tokens_produced = 1;
            position++;
            current_state = get_next_state(token.type, 0);
            continue;
        }

        // обработка правой скобки
        if (is_right_parenthesis(current_char)) {
            if (!is_transition_allowed(current_state, TOKEN_RIGHT_PAREN, 0)) return 0;

            parenthesis_balance--;
            if (parenthesis_balance < 0) return 0;

            MathToken token = {TOKEN_RIGHT_PAREN, (int)position, {0}};
            if (!append_to_array(output_tokens, token)) return 0;

            tokens_produced = 1;
            position++;
            current_state = get_next_state(token.type, 0);
            continue;
        }

        if (is_operator_char(current_char)) {
            MathToken token = {TOKEN_OPERATOR, (int)position, {0}};

            if (current_char == '-') {
                token.data.operator_type =
                    is_unary_operator_allowed(current_state) ? OPERATOR_UNARY_MINUS : OPERATOR_SUBTRACT;
            } else if (current_char == '+') {
                token.data.operator_type = OPERATOR_ADD;
            } else if (current_char == '*') {
                token.data.operator_type = OPERATOR_MULTIPLY;
            } else {
                token.data.operator_type = OPERATOR_DIVIDE;
            }

            if (!is_transition_allowed(current_state, token.type, token.data.operator_type)) {
                return 0;
            }

            if (!append_to_array(output_tokens, token)) return 0;

            tokens_produced = 1;
            position++;
            current_state = get_next_state(token.type, token.data.operator_type);
            continue;
        }
        return 0;
    }

    if (!tokens_produced) return 0;
    if (parenthesis_balance != 0) return 0;
    if (current_state == STATE_AFTER_OPERATOR || current_state == STATE_AFTER_LEFT_PAREN ||
        current_state == STATE_AFTER_FUNCTION)
        return 0;

    return 1;
}