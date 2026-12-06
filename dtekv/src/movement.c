#include "game-logic.h"
#include "game.h"

int piece_x, piece_y;

int is_down_legal() {
    for (int i = 0; i < 4; i++)
        if (active_cells[i] > CELLS - 11 || is_occupied(active_cells[i] + BOARD_COLS) == 1)
            return 0;
    return 1;
}

int is_right_legal() {
    for (int i = 0; i < 4; i++)
        if (active_cells[i] % BOARD_COLS == BOARD_COLS - 1 || is_occupied(active_cells[i] + 1) == 1)
            return 0;
    return 1;
}

int is_left_legal() {
    for (int i = 0; i < 4; i++)
        if (active_cells[i] % BOARD_COLS == 0 || is_occupied(active_cells[i] - 1) == 1)
            return 0;
    return 1;
}

int soft_drop() {
    if (is_down_legal() == 1) {
        for (int i = 0; i < 4; i++)
            active_cells[i] = active_cells[i] + BOARD_COLS;
        return 1;
    }
    return 0;
}

void move_right() {
    if (is_right_legal() == 1)
        for (int i = 0; i < 4; i++)
            active_cells[i] = active_cells[i] + 1;
}

void move_left() {
    if (is_left_legal() == 1)
        for (int i = 0; i < 4; i++)
            active_cells[i] = active_cells[i] - 1;
}
