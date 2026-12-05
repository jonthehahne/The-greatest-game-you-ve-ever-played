#include "game.h"

#include "graphics.h"
#include "pieces.h"

struct Cell cells[CELLS];

void initialize_gamestate() {
    // Clear entire screen
    draw_rect(0, 0, 320, 240, RGB(0, 0, 0));

    for (int i = 0; i < CELLS; i++)
        cells[i].color = RGB(7, 7, 0);

    create_j(0, 0, RGB(0, 0, 3));
}

void draw_cell(int cell_id, unsigned char color) {
    int cell_x = cell_id % 10;
    int cell_y = cell_id / 10;

    int x = 110 + 10 * cell_x;
    int y = 0 + 10 * cell_y;

    draw_rect(x, y, 10, 10, color);
}

void draw_curr_state() {
    for (int i = 0; i < CELLS; i++) {
        draw_cell(i, cells[i].color);
    }
}
