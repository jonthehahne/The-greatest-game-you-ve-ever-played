#include "game.h"
#include "pieces.h"

void spawn_t(int pos) {
    active_piece.cell[0] = pos + 1;
    active_piece.cell[1] = pos + BOARD_COLS;
    active_piece.cell[2] = pos + 1 + BOARD_COLS;
    active_piece.cell[3] = pos + 2 + BOARD_COLS;
}

void spawn_i(int pos) {
    active_piece.cell[0] = pos;
    active_piece.cell[1] = pos + BOARD_COLS;
    active_piece.cell[2] = pos + BOARD_COLS * 2;
    active_piece.cell[3] = pos + BOARD_COLS * 3;
}

void spawn_o(int pos) {
    active_piece.cell[0] = pos;
    active_piece.cell[1] = pos + 1;
    active_piece.cell[2] = pos + BOARD_COLS;
    active_piece.cell[3] = pos + 1 + BOARD_COLS;
}

void spawn_j(int pos) {
    active_piece.cell[0] = pos + 1;
    active_piece.cell[1] = pos + 1 + BOARD_COLS;
    active_piece.cell[2] = pos + BOARD_COLS * 2;
    active_piece.cell[3] = pos + 1 + BOARD_COLS * 2;
}

void spawn_l(int pos) {
    active_piece.cell[0] = pos;
    active_piece.cell[1] = pos + BOARD_COLS;
    active_piece.cell[2] = pos + BOARD_COLS * 2;
    active_piece.cell[3] = pos + 1 + BOARD_COLS * 2;
}

void spawn_z(int pos) {
    active_piece.cell[0] = pos;
    active_piece.cell[1] = pos + 1;
    active_piece.cell[2] = pos + 1 + BOARD_COLS;
    active_piece.cell[3] = pos + 2 + BOARD_COLS;
}

void spawn_s(int pos) {
    active_piece.cell[0] = pos + 1;
    active_piece.cell[1] = pos + 2;
    active_piece.cell[2] = pos + BOARD_COLS;
    active_piece.cell[3] = pos + 1 + BOARD_COLS;
}

void convert_local() {
    for (int i = 0; i < 4; i++) {
        active_piece.local_x[i] = active_piece.cell[i] % BOARD_COLS;
        active_piece.local_y[i] = active_piece.cell[i] / BOARD_COLS;
    }
}

void spawn_piece(int p) {
    if (p == 0) {
        spawn_t(3);
        active_piece.piece = T;
        convert_local();
    }
    if (p == 1) {
        spawn_i(3);
        active_piece.piece = I;
        convert_local();
    }
    if (p == 2) {
        spawn_o(4);
        active_piece.piece = O;
        convert_local();
    }
    if (p == 3) {
        spawn_j(3);
        active_piece.piece = J;
        convert_local();
    }
    if (p == 4) {
        spawn_l(3);
        active_piece.piece = L;
        convert_local();
    }
    if (p == 5) {
        spawn_z(3);
        active_piece.piece = Z;
        convert_local();
    }
    if (p == 6) {
        spawn_s(3);
        active_piece.piece = S;
        convert_local();
    }
}
