#include "game-logic.h"
#include "game.h"
#include "movement.h"

int get_x(int pos) {
    return pos % BOARD_COLS;
}

int get_y(int pos) {
    return pos / BOARD_COLS;
}

int get_pos(int x, int y) {
    return x + y * BOARD_COLS;
}

int get_leftmost() {
    int leftmost = BOARD_COLS;
    for (int i = 0; i < 4; i++)
        if (get_x(active_cells[i]) < leftmost) leftmost = get_x(active_cells[i]);
    return leftmost;
}

int get_highest() {
    int highest = BOARD_ROWS;
    for (int i = 0; i < 4; i++)
        if (get_y(active_cells[i]) < highest) highest = get_y(active_cells[i]);

    return highest;
}

int get_offset() {
    return get_leftmost() + get_highest() * BOARD_COLS;
}

void rotate_left() {
    int bounding_box = 0;
    switch (active_piece) {
        case I:
            bounding_box = 4;
            break;
        case O:
            bounding_box = 2;
            break;
        default:
            bounding_box = 3;
            break;
    }
    int offset = get_offset();
    for (int i = 0; i < 4; i++) {
        int box = active_cells[i] - offset;
        box = get_pos(
            bounding_box - 1 - get_y(box), get_x(box));
        active_cells[i] = box + offset;
    }
}

void rotate_right() {
}

void rotate(int dir) {
    if (dir == 0) rotate_left();
    if (dir == 1) rotate_right();
}
