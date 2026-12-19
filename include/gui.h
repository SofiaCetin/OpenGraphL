#include "tiny4D.h"

#define NB_BUTTONS 4

typedef struct Toolbar{
    Button list[NB_BUTTONS];
    int i_el;
    int x, y, w, h;
}Toolbar;

typedef struct Button{
    GLuint* icon;
    int w;
    int h;
}Button;

Toolbar* create_toolbar(int w, int h);
void gen_toolbar(Toolbar* tbar);
void free_toolbar(Toolbar** tbar);
void append_button(Toolbar* tbar, GLuint* icon, int w, int h);
void modify_icon(Button* btn, GLuint* new_icon);