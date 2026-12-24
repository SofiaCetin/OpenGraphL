#include "misc.h"

void drawHorizontalLine(int start_x, int end_x, int y, GLuint color){
    int s_w = gl4dpGetWidth(), s_h = gl4dpGetHeight();
    if (!_in_screen(start_x, y, s_w, s_h)){
        return;
    }
    while(start_x != end_x && _in_screen(start_x, y, s_w, s_h)){
        _put_pixel(start_x, y, color);
        start_x++;
    }
}

void drawVerticalLine(int start_y, int end_y, int x, GLuint color){
    int s_w = gl4dpGetWidth(), s_h = gl4dpGetHeight();
    if (!_in_screen(x, start_y, s_w, s_h)){
        return;
    }
    while (start_y != end_y && _in_screen(x, start_y, s_w, s_h)){
        _put_pixel(x, start_y, color);
        start_y++;
    }
}

void drawBresenhamLine(int x1, int y1, int x2, int y2, GLuint color){
    // Bresenham algorithm
    
    int s_w = gl4dpGetWidth(), s_h = gl4dpGetHeight();
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int pasX = x2 >= x1 ? 1 : -1;
    int pasY = y2 >= y1 ? 1 : -1;
    int e;

    if (dx >= dy){
        e = -dx;
        for (int i = 0; i <= dx; i++){
            if(_in_screen(x1, y1, s_w, s_h))
                _put_pixel(x1, y1, color);
            e += 2 * dy;
            if (e >= 0){
                y1 += pasY;
                e -= 2 * dx;
            }
            x1 += pasX;
        }
    }
    else{
        e = -dy;
        for (int i = 0; i <= dy; i++){
            if(_in_screen(x1, y1, s_w, s_h))
                _put_pixel(x1, y1, color);
            e += 2 * dx;
            if (e >= 0){
                x1 += pasX;
                e -= 2 * dy;
            }
            y1 += pasY;
        }
    }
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
