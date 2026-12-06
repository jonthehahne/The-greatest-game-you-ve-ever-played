//Auth. Jonathan
#include "game-logic.h"
#include "game.h"
#include "movement.h"
#include "pieces.h"

static const int KICK_DX[] = {0, -1, 1, -2, 2, 0, -1, 1};
static const int KICK_DY[] = {0,  0, 0,  0, 0, -1, -1, -1};
#define KICKS 8

int collides(int nx[4], int ny[4], int lx, int ly) {
    for (int i = 0; i < 4; i++) {
        int x = nx[i] + lx + active_piece.x_pos;
        int y = ny[i] + ly + active_piece.y_pos;
        if (x < 0 || x >= BOARD_COLS ) return 1;
        if (y < 0 || y >= BOARD_ROWS) return 1;
        if (is_occupied(x + y * BOARD_COLS)) return 1;
    }
    return 0;
}

void rotate(int dir) {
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
        int lx = active_piece.local_x[i];
        int ly = active_piece.local_y[i];
        if (dir==1) {
            new_x[i] = box - 1 - active_piece.local_y[i];
            new_y[i] = lx;
        } else {
            new_x[i] = ly;
            new_y[i] = box - 1 - lx;
        }
    }
    for (int k = 0; k < KICKS; k++) {
        if (!collides(new_x, new_y, KICK_DX[k], KICK_DY[k])) {
            for (int i = 0; i < 4; i++) {
                active_piece.local_x[i] = new_x[i];
                active_piece.local_y[i] = new_y[i];
            }
            active_piece.x_pos += KICK_DX[k];
            active_piece.y_pos += KICK_DY[k];
            from_local();
            return;
        }
    }
}

void rotate_right() { rotate(1); }
void rotate_left()  { rotate(-1); }