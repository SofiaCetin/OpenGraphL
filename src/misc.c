#include "misc.h"

void drawHorizontalLine(int start_x, int end_x, int y, int w, int h, GLuint color){
    if (!_in_screen(start_x, y, w, h)){
        return;
    }
    while(start_x != end_x && _in_screen(start_x, y, w, h)){
        _put_pixel(start_x, y, color);
        start_x++;
    }
}

void drawVerticalLine(int start_y, int end_y, int x, int w, int h, GLuint color){
    if (!_in_screen(x, start_y, w, h)){
        return;
    }
    while (start_y != end_y && _in_screen(x, start_y, w, h)){
        _put_pixel(x, start_y, color);
        start_y++;
    }
}