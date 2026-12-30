#ifndef GUI_H
#define GUI_H

#include "tiny4D.h"

#define NB_BUTTONS 4
#define BUTTONS_WIDTH 32

typedef enum Icon{
    ZoomIn,
    ZoomOut,
    MagicPen,
    ResetPos
}Icon;

typedef struct Button{
    Icon type;
    void (*function)(void);
    GLuint* icon;
    int x, y, w, h;
}Button;

typedef struct Toolbar{
    Button list[NB_BUTTONS];
    int i_el;
    int spacing;
    int x, y, w, h;
}Toolbar;

// Buttons functions

Button create_button(GLuint* icon, int w, int h, Icon type, void (*function)(void));
void draw_button(Button* btn);
void append_button(Toolbar* tbar, Button button);
void modify_icon(Button* btn, GLuint* new_icon);
void free_button(Button* btn);

// Toolbar functions

Toolbar* create_toolbar(int x, int y, int spacing);
void draw_toolbar(Toolbar* tbar);
void free_toolbar(Toolbar** tbar);

#endif
