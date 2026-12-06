//Auth. Cristopher
#include "graphics.h"

static volatile unsigned char* const VGA = (volatile unsigned char*)0x08000000;

void draw_pixel(int x, int y, unsigned char color) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT)
        return;
    VGA[y * VGA_WIDTH + x] = color;
}

void draw_rect(int x, int y, int w, int h, unsigned char color) {
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++)
            draw_pixel(x + i, y + j, color);
}
