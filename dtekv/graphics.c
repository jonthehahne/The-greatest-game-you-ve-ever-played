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

static const unsigned char piece_colors[10] = {
    RGB(7, 0, 0),  // red
    RGB(7, 0, 3),  // magenta
    RGB(4, 0, 3),  // purple
    RGB(0, 0, 3),  // blue
    RGB(0, 1, 2),  // navy
    RGB(0, 4, 2),  // teal
    RGB(0, 3, 0),  // green
    RGB(3, 1, 0),  // brown
    RGB(2, 2, 1),  // grey
};
