#ifndef TERMINAL_GRAPH_H
#define TERMINAL_GRAPH_H

#include "../computation/rpn_evaluator.h"

#define GRAPH_DISPLAY_WIDTH 80
#define GRAPH_DISPLAY_HEIGHT 25

void render_graph_in_terminal(const GraphPoint *points);

#endif