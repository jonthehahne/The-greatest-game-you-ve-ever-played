#include "graphics.h"

static volatile unsigned char* const VGA = (volatile unsigned char*)0x08000000;

void draw_pixel(int x, int y, unsigned char color) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT)
        return;
    VGA[y * VGA_WIDTH + x] = color;
}
