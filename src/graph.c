#include "graph.h"

Graph* create_graph(float scale, int origin_x, int origin_y, GLuint x_axis_color, GLuint y_axis_color){
    Graph* new = malloc(sizeof *new);
    if (new == NULL){
        ERROR("malloc: failed to create graph");
    }
    new->scale = scale;
    new->origin_x = origin_x;
    new->origin_y = origin_y;
    new->x_axis_color = x_axis_color;
    new->y_axis_color = y_axis_color;
    return new;
}

void draw_graph(Graph* graph);

void change_graph_color(Graph* graph, GLuint x_col, GLuint y_col){
    graph->x_axis_color = x_col;
    graph->y_axis_color = y_col;
    draw_graph(graph);
}

void change_graph_scale(Graph* graph, float new_scale){
    graph->scale = new_scale;
    draw_graph(graph);
}