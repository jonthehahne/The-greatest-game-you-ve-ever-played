//Auth. Joanthan
#include "pieces.h"

#include "game.h"

struct Piece active_piece;

void to_local() {
    for (int i = 0; i < 4; i++) {
        active_piece.local_x[i] = (active_piece.cell[i] % BOARD_COLS) - active_piece.x_pos;
        active_piece.local_y[i] = (active_piece.cell[i] / BOARD_COLS) - active_piece.y_pos;
    }
}

void from_local() {
    for (int i = 0; i < 4; i++) {
        active_piece.cell[i] = active_piece.local_x[i] + active_piece.x_pos + BOARD_COLS * (active_piece.local_y[i] + active_piece.y_pos);
    }
}
