#ifndef _GRAPH_H
#  define _GRAPH_H

#include "tiny4D.h"

typedef struct Graph {
    int scale;
    int origin_x;
    int origin_y;
    GLuint x_axis_color;
    GLuint y_axis_color;
} Graph;

Graph* create_graph(int scale, int origin_x, int origin_y, GLuint x_axis_color, GLuint y_axis_color);
void change_graph_color(Graph* graph, GLuint x_col, GLuint y_col);
void draw_graph(Graph* graph, int s_w, int s_h);

#endif
