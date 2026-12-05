#include "graphics.h"

// Board:
// px 110-220 (WIDTH = 100px)
// px 0-240   (HEIGHT = 240px)
// Cells: 10x10 px

// color (7,7,0) (yellow) means empty
struct Cell {
    unsigned char color;
};

struct Cell cells[240];

void initialize_gamestate() {
    // Clear entire screen
    draw_rect(0, 0, 320, 240, RGB(0, 0, 0));

    for (int i = 0; i < 240; i++)
        cells[i].color = RGB(7, 7, 0);
}

void draw_cell(int cell_id, unsigned char color) {
    int cell_x = cell_id % 10;
    int cell_y = cell_id / 10;

    int x = 110 + 10 * cell_x;
    int y = 0 + 10 * cell_y;

    draw_rect(x, y, 10, 10, color);
}

void draw_curr_state() {
    for (int i = 0; i < 240; i++) {
        draw_cell(i, cells[i].color);
    }
}
