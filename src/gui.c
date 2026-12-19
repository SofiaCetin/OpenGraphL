#include "tiny4D.h"
#include "gui.h"

Toolbar* create_toolbar(int w, int h){
    Toolbar* res = malloc(sizeof *res);
    if (res == NULL){
        exit(1);
    }
    res->i_el = 0;
    res->w = w;
    res->h = h;
    return res;
}

void append_button(Toolbar* tbar, GLuint* icon, int w, int h){
    if (tbar == NULL || icon == NULL){
        exit(1);
    }

    Button new_button = {.icon = icon, .w = w, .h = h};
    tbar->list[tbar->i_el] = new_button;
    tbar->i_el++;
}

void modify_icon(Button* btn, GLuint* new_icon){
    if (btn == NULL || new_icon == NULL){
        exit(1);
    }
    *btn->icon = new_icon;
}

void gen_toolbar(Toolbar* tbar){
    
}

void free_toolbar(Toolbar** tbar){
    if (tbar == NULL || *tbar == NULL){
        return;
    }
    for (int i = 0; i < (*tbar)->i_el; i++){
        free((*tbar)->list[i].icon);
    }
    (*tbar)->i_el = 0;
    free(*tbar);
    *tbar = NULL;
}