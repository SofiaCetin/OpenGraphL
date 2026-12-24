#include "graph.h"
#include "misc.h"

Graph* create_graph(int scale, int origin_x, int origin_y, char* expr, GLuint x_axis_color, GLuint y_axis_color){
    Graph* new = malloc(sizeof *new);
    if (new == NULL){
        exit(1);
    }
    new->scale = scale;
    new->origin_x = origin_x;
    new->origin_y = origin_y;
    new->function = expr;
    new->x_axis_color = x_axis_color;
    new->y_axis_color = y_axis_color;
    return new;
}

void draw_graph(Graph* graph){
    gl4dpClearScreenWith(_rgb(255, 255, 255));
    int s_w = gl4dpGetWidth(), s_h = gl4dpGetHeight();
    // First step: draw the grid

    // x axis
    for (int i = graph->origin_y % graph->scale; i < s_h; i += graph->scale){
        drawHorizontalLine(0, s_w, i, _rgb(200, 200, 200));
    }

    // y axis
    for (int i = graph->origin_x % graph->scale; i < s_w; i += graph->scale){
        drawVerticalLine(0, s_h, i, _rgb(200, 200, 200));
    }

    // Second step: draw the origins

    //x axis
    int i = 0;
    while (i != graph->origin_y && i < s_h){
        i++;
    }
    drawHorizontalLine(0, s_w, i, _rgb(0, 0, 255));

    // y axis
    i = 0;
    while (i != graph->origin_x && i < s_w){
        i++;
    }
    drawVerticalLine(0, s_h, i, _rgb(255, 0, 0));

    gl4dpScreenHasChanged();
}

void change_graph_color(Graph* graph, GLuint x_col, GLuint y_col){
    graph->x_axis_color = x_col;
    graph->y_axis_color = y_col;
    draw_graph(graph);
}

void change_graph_origin(Graph* graph, int new_x_origin, int new_y_origin){
    graph->origin_x = new_x_origin;
    graph->origin_y = new_y_origin;
    draw_graph(graph);
}

void change_graph_scale(Graph* graph, int new_scale){
    // On a limit range because of a segfault(might fix that later if possible)

    if (new_scale > 2 && new_scale < 200){
        int old_scale = graph->scale;
        int cx = gl4dpGetWidth() / 2;
        int cy = gl4dpGetHeight() / 2;
        graph->origin_x = cx + (graph->origin_x - cx) * new_scale / old_scale;
        graph->origin_y = cy + (graph->origin_y - cy) * new_scale / old_scale;
        graph->scale = new_scale;
        draw_graph(graph);
    }
}

void free_graph(Graph** graph){
    if (graph == NULL || *graph == NULL){
        return;
    }

    free(*graph);
    *graph = NULL;
}
