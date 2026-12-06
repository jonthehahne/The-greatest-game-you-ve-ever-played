#include "game-logic.h"
#include "game.h"
#include "movement.h"
#include "pieces.h"

void rotate_right() {
    int box;
    switch (active_piece.piece) {
        case I:
            box = 4;
            break;
        case O:
            return;
        default:
            box = 3;
            break;
    }
    int new_x[4];
    int new_y[4];
    for (int i = 0; i < 4; i++) {
        new_x[i] = box - 1 - active_piece.local_y[i];
        new_y[i] = active_piece.local_x[i];
    }
    for (int i = 0; i < 4; i++) {
        active_piece.local_x[i] = new_x[i];
        active_piece.local_y[i] = new_y[i];
    }
    from_local();
}
