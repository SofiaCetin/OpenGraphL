#ifndef _MISC_H
#  define _MISC_H

#include "tiny4D.h"

void drawHorizontalLine(int start_x, int end_x, int y, GLuint color);
void drawVerticalLine(int start_y, int end_y, int x, GLuint color);
void drawBresenhamLine(int x0, int y0, int x1, int y1, GLuint color);
GLuint* bmp_to_tab(const char *path, int *w, int *h);

#endif
