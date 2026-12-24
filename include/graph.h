#ifndef _GRAPH_H
#  define _GRAPH_H

#include "tiny4D.h"
#include "tree.h"

typedef struct Graph {
    int scale;
    int origin_x;
    int origin_y;
    char* function;
    Node* ast;
    List tokens;
    GLuint x_axis_color;
    GLuint y_axis_color;
} Graph;

Graph* create_graph(int scale, int origin_x, int origin_y, char* expr, GLuint x_axis_color, GLuint y_axis_color);
void change_graph_color(Graph* graph, GLuint x_col, GLuint y_col);
void change_graph_scale(Graph* graph, int new_scale);
void change_graph_origin(Graph* graph, int new_x_origin, int new_y_origin);
void draw_graph(Graph* graph);
void free_graph(Graph** graph);


#endif
