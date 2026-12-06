//Auth. Jonathan
#include "game-logic.h"
#include "game.h"
#include "pieces.h"

int is_down_legal() {
    for (int i = 0; i < 4; i++)
        if (active_piece.cell[i] > CELLS - 11 || is_occupied(active_piece.cell[i] + BOARD_COLS) == 1)
            return 0;
    return 1;
}

int is_right_legal() {
    for (int i = 0; i < 4; i++)
        if (active_piece.cell[i] % BOARD_COLS == BOARD_COLS - 1 || is_occupied(active_piece.cell[i] + 1) == 1)
            return 0;
    return 1;
}

int is_left_legal() {
    for (int i = 0; i < 4; i++)
        if (active_piece.cell[i] % BOARD_COLS == 0 || is_occupied(active_piece.cell[i] - 1) == 1)
            return 0;
    return 1;
}

int soft_drop() {
    if (is_down_legal() == 1) {
        for (int i = 0; i < 4; i++) 
            active_piece.cell[i] = active_piece.cell[i] + BOARD_COLS;
        active_piece.y_pos += 1;
        return 1;
        }
    return 0;
}

void move_right() {
    if (is_right_legal() == 1) {
        for (int i = 0; i < 4; i++)
            active_piece.cell[i] = active_piece.cell[i] + 1;
        active_piece.x_pos += 1;
    }
}

void move_left() {
    if (is_left_legal() == 1) {
        for (int i = 0; i < 4; i++)
            active_piece.cell[i] = active_piece.cell[i] - 1;
        active_piece.x_pos += -1;
    }
}
