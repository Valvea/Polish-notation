#include "terminal_graph.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

void render_graph_in_terminal(const GraphPoint *points) {
    if (!points) return;

    char display_grid[GRAPH_DISPLAY_HEIGHT][GRAPH_DISPLAY_WIDTH];
    //  инициализируем сетку
    //  вычисляем точки графика
    //  выводим график

    for (int i = 0; i < GRAPH_DISPLAY_HEIGHT; i++) {
        for (int j = 0; j < GRAPH_DISPLAY_WIDTH; j++) {
            display_grid[i][j] = '.';
        }
    }

    double y_values[GRAPH_DISPLAY_HEIGHT];
    for (int i = 0; i < GRAPH_DISPLAY_HEIGHT; i++) {
        y_values[i] = 1.0 + i * (-1.0 / (GRAPH_DISPLAY_HEIGHT - 1)) * 2.0;
    }

    for (int x = 0; x < GRAPH_DISPLAY_WIDTH; x++) {
        if (points[x].y_coordinate <= 1.0 && points[x].y_coordinate >= -1.0) {
            double min_diff = 1000.0;
            int best_row = -1;

            for (int row = 0; row < GRAPH_DISPLAY_HEIGHT; row++) {
                double diff = fabs(y_values[row] - points[x].y_coordinate);
                if (diff < min_diff) {
                    min_diff = diff;
                    best_row = row;
                }
            }

            if (best_row >= 0 && best_row < GRAPH_DISPLAY_HEIGHT) {
                display_grid[best_row][x] = '*';
            }
        }
    }

    for (int row = 0; row < GRAPH_DISPLAY_HEIGHT; row++) {
        for (int col = 0; col < GRAPH_DISPLAY_WIDTH; col++) {
            printf("%c", display_grid[row][col]);
        }
        if (row < GRAPH_DISPLAY_HEIGHT - 1) printf("\n");
    }
}