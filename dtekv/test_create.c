#include "game.h"
#include "graphics.h"
//Shapes: T I O J L Z S
// Cells[240], 10 * 24

void fill_cell(int x, int y, unsigned char color) {
    cells[x + y * 10].color = color;
}

void clear_cell(int x, int y) {
    cells[x + y * 10].color = RGB(7,7,0);
}

void create_t(int x, int y, unsigned char color) {
    fill_cell(x+1,y, color);
    fill_cell(x, y+1, color);
    fill_cell(x+1, y+1, color);
    fill_cell(x+2, y+1, color);
}

void create_i(int x, int y, unsigned char color) {
    fill_cell(x, y, color);
    fill_cell(x, y+1, color);
    fill_cell(x, y+2, color);
    fill_cell(x, y+3, color);
}

void create_o(int x, int y, unsigned char color) {
    fill_cell(x, y, color);
    fill_cell(x+1, y, color);
    fill_cell(x, y+1, color);
    fill_cell(x+1, y+1, color);
}

void create_j(int x, int y, unsigned char color) {
    fill_cell(x+1, y, color);
    fill_cell(x+1, y+1, color);
    fill_cell(x+1, y+2, color);
    fill_cell(x, y+2, color);
}

void create_l(int x, int y, unsigned char color) {
    fill_cell(x, y, color);
    fill_cell(x, y+1, color);
    fill_cell(x, y+2, color);
    fill_cell(x+1, y+2, color);
}

void create_z(int x, int y, unsigned char color) {
    fill_cell(x, y, color);
    fill_cell(x+1, y, color);
    fill_cell(x+1, y+1, color);
    fill_cell(x+2, y+1, color);
}

void create_s(int x, int y, unsigned char color) {
    fill_cell(x+1, y, color);
    fill_cell(x+2, y, color);
    fill_cell(x, y+1, color);
    fill_cell(x+1, y+1, color);
}