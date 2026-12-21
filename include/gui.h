#include "tiny4D.h"

#define NB_BUTTONS 5
#define BUTTONS_WIDTH 32

typedef enum Icons{
    ZoomIn,
    ZoomOut,
    MagicPen,
    Settings,
    ResetPos
}Icons;

typedef struct Button{
    GLuint* icon;
    int x, y, w, h;
}Button;

typedef struct Toolbar{
    Button list[NB_BUTTONS];
    int i_el;
    int spacing;
    int x, y, w, h;
}Toolbar;

Button create_button(const char *icon_path);
void draw_button(Button* btn);
GLuint* bmp_to_tab(const char *path, int *w, int *h);
void append_button(Toolbar* tbar, Button button);
void modify_icon(Button* btn, GLuint* new_icon);
void free_button(Button* btn);

Toolbar* create_toolbar(int x, int y, int spacing);
void draw_toolbar(Toolbar* tbar);
void free_toolbar(Toolbar** tbar);
