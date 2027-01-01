#include "graph.h"
#include "misc.h"
#include "script.h"

Graph* create_graph(int scale, int origin_x, int origin_y, char* expr, GLuint x_axis_color, GLuint y_axis_color){
    Graph* new = malloc(sizeof *new);
    if (new == NULL){
        exit(1);
    }
    new->scale = scale;
    new->origin_x = origin_x;
    new->origin_y = origin_y;
    new->function = expr;
    new->tokens = expr_lexer(expr);
    new->ast = (new->tokens != NULL) ? parse_expr(&new->tokens) : NULL;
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

    // x axis
    if (graph->origin_y >= 0 && graph->origin_y < s_h){
        drawHorizontalLine(0, s_w, graph->origin_y, graph->x_axis_color);
    }
    // y axis
    if (graph->origin_x >= 0 && graph->origin_x < s_w){
        drawVerticalLine(0, s_h, graph->origin_x, graph->y_axis_color);
    }

    // Third step: draw the function
    if (graph->ast != NULL){
        int prev_px = -1, prev_py = -1;
        for (int px = 0; px < s_w; px++){
            double x_math = (double)(px - graph->origin_x) / graph->scale;
            int skip = 0;
            double y_math = get_point(graph->ast, x_math, &skip);
            if (skip){
                prev_px = -1;
                continue;
            }
            int py = graph->origin_y + (int)round(y_math * graph->scale);
            if (_in_screen(px, py, s_w, s_h)){
                if (prev_px >= 0 && _in_screen(prev_px, prev_py, s_w, s_h)){
                    drawBresenhamLine(prev_px, prev_py, px, py, _rgb(0, 0, 0));
                }
                else{
                    _put_pixel(px, py, _rgb(0, 0, 0));
                }
                prev_px = px;
                prev_py = py;
            } else {
                prev_px = -1;
                prev_py = -1;
            }
        }
    }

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
    // On a limit range because of possible segfaults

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

    if ((*graph)->ast != NULL)
        free_parsed_expr((*graph)->ast, &(*graph)->tokens);
    else if ((*graph)->tokens != NULL)
        delete_list(&(*graph)->tokens);
    free(*graph);
    *graph = NULL;
}
