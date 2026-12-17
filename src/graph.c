#include "graph.h"
#include "misc.h"

Graph* create_graph(float scale, int origin_x, int origin_y, GLuint x_axis_color, GLuint y_axis_color){
    Graph* new = malloc(sizeof *new);
    if (new == NULL){
        exit(1);
    }
    new->scale = scale;
    new->origin_x = origin_x;
    new->origin_y = origin_y;
    new->x_axis_color = x_axis_color;
    new->y_axis_color = y_axis_color;
    return new;
}

void draw_graph(Graph* graph, int s_w, int s_h){

    // First step: draw the grid
    
    // x axis
    for (int i = 0; i < s_h; i += graph->scale){
        if (i == graph->origin_x){
            drawHorizontalLine(0, s_w, i, s_w, s_h, _rgba(255, 0, 0, 255));
        }
        else{
            drawHorizontalLine(0, s_w, i, s_w, s_h, _rgba(150, 150, 150, 255));
        }
    }

    // y axis
    for (int i = 0; i < s_w; i += graph->scale){
        if (i == graph->origin_y){
            drawVerticalLine(0, s_h, i, s_w, s_h, _rgba(255, 0, 0, 255));
        }
        else{
            drawVerticalLine(0, s_h, i, s_w, s_h, _rgba(150, 150, 150, 255));
        }
    }

    gl4dpScreenHasChanged();
}

void change_graph_color(Graph* graph, GLuint x_col, GLuint y_col){
    graph->x_axis_color = x_col;
    graph->y_axis_color = y_col;
}

void change_graph_scale(Graph* graph, float new_scale){
    graph->scale = new_scale;
}