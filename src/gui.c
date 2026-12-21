#include "tiny4D.h"
#include "gui.h"

Toolbar* create_toolbar(int x, int y, int spacing){
    Toolbar* res = malloc(sizeof *res);
    if (res == NULL){
        exit(1);
    }
    res->x = x;
    res->y = y;
    res->spacing = spacing;
    res->w = 0;
    res->h = 0;
    res->i_el = 0;
    return res;
}

void append_button(Toolbar* tbar, Button button){
    if (tbar == NULL || button.icon == NULL){
        exit(1);
    }

    button.x = tbar->x + tbar->w;
    button.y = tbar->y;
    tbar->list[tbar->i_el] = button;
    tbar->w += button.w;
    if (tbar->i_el != NB_BUTTONS - 1){
        tbar->w += tbar->spacing;
    }
    tbar->i_el++;
}

Button create_button(const char *icon_path){
    int w, h;
    Button res;
    GLuint* icon = bmp_to_tab(icon_path, &w, &h);
    res.icon = icon;
    res.w = w;
    res.h = h;

    return res;
}

void modify_icon(Button* btn, GLuint* new_icon){
    if (btn == NULL || new_icon == NULL){
        exit(1);
    }
    *btn->icon = *new_icon;
}

void draw_button(Button* btn){
    if (btn == NULL){
        return;
    }

    for (int row = 0; row < btn->h; row++){
        for (int col = 0; col < btn->w; col++){
            if (btn->icon[(btn->h - 1 - row) * btn->w + col]) {
                gl4dpSetColor(btn->icon[(btn->h - 1 - row) * btn->w + col]);
                gl4dpPutPixel(btn->x + col, btn->y + row);
            }
        }
    }
}

void free_button(Button* btn){
    if (btn == NULL){
        return;
    }
    free(btn->icon);
}

void draw_toolbar(Toolbar* tbar){
    if (tbar == NULL){
        return;
    }
    for (int i = 0; i < tbar->i_el; i++) {
        draw_button(&tbar->list[i]);
    }
}

void free_toolbar(Toolbar** tbar){
    if (tbar == NULL || *tbar == NULL){
        return;
    }
    for (int i = 0; i < (*tbar)->i_el; i++){
        free_button(&(*tbar)->list[i]);
    }
    (*tbar)->i_el = 0;
    free(*tbar);
    *tbar = NULL;
}

GLuint* bmp_to_tab(const char *path, int *w, int *h){
    SDL_Surface *s = SDL_LoadBMP(path);
    if (!s) return NULL;
    *w = s->w;
    *h = s->h;
    int n = s->w * s->h;
    GLuint* tab = malloc(n * sizeof(GLuint));
    Uint8 r, g, b;
    for (int i = 0; i < n; i++) {
        SDL_GetRGB(((Uint32 *)s->pixels)[i], s->format, &r, &g, &b);
        tab[i] = (r == 255 && g == 255 && b == 255) ? 0 : _rgb(r, g, b);
    }
    SDL_FreeSurface(s);
    return tab;
}