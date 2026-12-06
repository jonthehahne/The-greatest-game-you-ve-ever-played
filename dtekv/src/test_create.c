//Auth. Jonathan
#include "game.h"
#include "graphics.h"
//Shapes: T I O J L Z S

void fill_cell(int x, int y, unsigned char color) {
    cells[x + y * BOARD_COLS].color = color;
}

void clear_cell(int x, int y) {
    cells[x + y * BOARD_COLS].color = BG_COLOR;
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