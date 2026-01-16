#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "computation/rpn_evaluator.h"
#include "parsing/expression_parser.h"
#include "visualization/terminal_graph.h"

int main() {
    char user_input[256];

    if (!fgets(user_input, sizeof(user_input), stdin)) {  // прием из stdin в user_input
        printf("n/a");
        return 1;
    }

    for (int i = 0; user_input[i]; i++) {  // если есть переносы строки меняем на конец строки
        if (user_input[i] == '\n') {
            user_input[i] = '\0';
            break;
        }
    }

    // парсинг
    TokenArray parsed_tokens;                    // объявляем тTokenArray(vector)
    if (!initialize_array(&parsed_tokens, 0)) {  // инициализируем с размером 0
        return 1;
    }

    if (!parse_mathematical_expression(user_input, &parsed_tokens)) {
        printf("n/a");
        free_array(&parsed_tokens);
        return 1;
    }

    // конвертация в RPN
    TokenArray rpn_expression = (TokenArray){0};
    if (!convert_expression_to_rpn(&parsed_tokens, &rpn_expression)) {
        printf("n/a");
        free_array(&parsed_tokens);
        free_array(&rpn_expression);
        return 1;
    }

    // вычисление точек графика
    GraphPoint *graph_points = NULL;
    int points_count = 0;

    if (!compute_graph_points(&rpn_expression, 4 * M_PI / 79, &graph_points, &points_count)) {
        printf("n/a");
        free(graph_points);
        free_array(&parsed_tokens);
        free_array(&rpn_expression);
        return 1;
    }

    // визуализация графика
    if (points_count > 0) {
        render_graph_in_terminal(graph_points);
    } else {
        printf("n/a");
    }

    free(graph_points);
    free_array(&parsed_tokens);
    free_array(&rpn_expression);

    return 0;
}