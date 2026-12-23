#include "tiny4D.h"
#include "graph.h"
#include "gui.h"

#define WIDTH 640
#define HEIGHT 480

static Graph* graph = NULL;
static Toolbar* toolbar = NULL;
static int default_scale, default_x, default_y;
static SDL_Cursor* arrow_cursor;
static SDL_Cursor* hand_cursor;
static Button zoom_in, zoom_out, magic_pen, reset_pos;

void ciao(void);
void dessine(void);
void hover(int x, int y);
void click(int button, int state, int x, int y);
void _zoom_in(void);
void _zoom_out(void);
void _magic_pen(void);
void _reset_pos(void);
void keyboard_controls(int keycode);
int mouse_on_btn(int mouse_x, int mouse_y, Button* button);

int main(int argc, char ** argv) {
    if (argc != 2){
        printf("usage: ./opengraphl EXPRESSION\nexample: ./opengraphl 2x+3");
        return 1;
    }

    if(!gl4duwCreateWindow(argc, argv, "OpenGraphL", 0, 0, WIDTH, HEIGHT, GL4DW_SHOWN)){
        return 1;
    }

    gl4dpInitScreen();

    arrow_cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
    hand_cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
    if (arrow_cursor == NULL || hand_cursor == NULL){
        return 1;
    }

    int tb_spacing = 10;
    default_scale = 20;
    default_x = gl4dpGetWidth() / 2;
    default_y = gl4dpGetHeight() / 2;
    graph = create_graph(default_scale, default_x, default_y, argv[1], _rgb(255, 255, 255), _rgb(255, 255, 255));
    toolbar = create_toolbar((WIDTH - (BUTTONS_WIDTH * NB_BUTTONS) - (tb_spacing * (NB_BUTTONS - 1))) - 5, 5, tb_spacing);

    zoom_in = create_button("assets/plus.bmp", ZoomIn, *_zoom_in);
    zoom_out = create_button("assets/minus.bmp", ZoomOut, *_zoom_out);
    magic_pen = create_button("assets/magic-pen.bmp", MagicPen, *_magic_pen);
    reset_pos = create_button("assets/rotate-ccw.bmp", ResetPos, *_reset_pos);

    append_button(toolbar, zoom_in);
    append_button(toolbar, zoom_out);
    append_button(toolbar, magic_pen);
    append_button(toolbar, reset_pos);

    if (graph == NULL){
        return 1;
    }
    gl4dpClearScreenWith(_rgb(255, 255, 255));
    atexit(ciao);
    gl4duwPassiveMotionFunc(hover);
    gl4duwMouseFunc(click);
    gl4duwKeyDownFunc(keyboard_controls);
    gl4duwDisplayFunc(dessine);
    gl4duwMainLoop();
    return 0;
}

void ciao(void) {
    free_graph(&graph);
    free_toolbar(&toolbar);
    gl4duClean(GL4DU_ALL);
}

void dessine(void){
    draw_graph(graph);
    draw_toolbar(toolbar);
    gl4dpUpdateScreen(NULL);
}

void keyboard_controls(int keycode){
    if (graph == NULL){
        exit(1);
    }

    switch(keycode){

        case GL4DK_z:
        // Zoom in
        change_graph_scale(graph, graph->scale + (graph->scale / 3));
        break;

        case GL4DK_a:
        // Zoom out
        change_graph_scale(graph, graph->scale - (graph->scale / 3));
        break;

        case GL4DK_UP:
        // Move up
        change_graph_origin(graph, graph->origin_x, graph->origin_y - graph->scale);
        break;

        case GL4DK_DOWN:
        // Move down
        change_graph_origin(graph, graph->origin_x, graph->origin_y + graph->scale);
        break;

        case GL4DK_LEFT:
        // Move left
        change_graph_origin(graph, graph->origin_x + graph->scale, graph->origin_y);
        break;

        case GL4DK_RIGHT:
        // Move right
        change_graph_origin(graph, graph->origin_x - graph->scale, graph->origin_y);
        break;

        default:
        break;

    }
}

int mouse_on_btn(int mouse_x, int mouse_y, Button* button){
    if (button == NULL){
        return 0;
    }

    if(mouse_x >= button->x && mouse_x <= (button->x + button->w) &&
        mouse_y >= button->y && mouse_y <= (button->y + button->h)){
        return 1;
    }
    else{
        return 0;
    }
}

void hover(int x, int y){
    if (toolbar == NULL){
        return;
    }

    // Inversion des coordonnées(en SDL, y=0 se situe en haut)
    y = gl4dpGetHeight() - 1 - y;
    for (int i = 0; i < toolbar->i_el; i++){
        if (mouse_on_btn(x, y, &(toolbar->list[i]))){
            SDL_SetCursor(hand_cursor);
            return;
        }
    }
    SDL_SetCursor(arrow_cursor);
}

void click(int button, int state, int x, int y){
    // Inversion des coordonnées(en SDL, y=0 se situe en haut)
    y = gl4dpGetHeight() - 1 - y;
    if (button == GL4D_BUTTON_LEFT && state == SDL_PRESSED){
        for (int i = 0; i < toolbar->i_el; i++){
            if (mouse_on_btn(x, y, &(toolbar->list[i]))){
                (toolbar->list[i]).function();
                return;
            }
        }
    }
}

void _zoom_in(void){
    change_graph_scale(graph, graph->scale + (graph->scale / 3));
}

void _zoom_out(void){
    change_graph_scale(graph, graph->scale - (graph->scale / 3));
}

void _magic_pen(void){
    printf("magic pen");
}

void _reset_pos(void){
    change_graph_scale(graph, default_scale);
    change_graph_origin(graph, default_x, default_y);
}
