#include "game.h"
#include "game-logic.h"
#include "movement.h"




//math

int get_x(int pos) {
    return pos % BOARD_COLS;
}

int get_y(int pos) {
    return pos / BOARD_COLS;
}

int get_pos(int x, int y) {
    return x + y * BOARD_COLS;
}

void rotate_left() {
    int bounding_box = 0;
    switch (active_piece)
    {
    case I: bounding_box = 4; break;
    case O: bounding_box = 2; break;
    default: bounding_box = 3; break;
    }
    for (int i = 0; i < 4; i++) {
        active_cells[i] = get_pos(
            bounding_box - 1 - get_y(active_cells[i]), get_x(active_cells[i])
        );
    }
}

