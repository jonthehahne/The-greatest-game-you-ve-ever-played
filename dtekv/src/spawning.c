#include "game.h"

void spawn_t(int pos) {
    active_cells[0] = pos + 1;
    active_cells[1] = pos + BOARD_COLS;
    active_cells[2] = pos + 1 + BOARD_COLS;
    active_cells[3] = pos + 2 + BOARD_COLS;
}

void spawn_i(int pos) {
    active_cells[0] = pos;
    active_cells[1] = pos + BOARD_COLS;
    active_cells[2] = pos + BOARD_COLS * 2;
    active_cells[3] = pos + BOARD_COLS * 3;
}

void spawn_o(int pos) {
    active_cells[0] = pos;
    active_cells[1] = pos + 1;
    active_cells[2] = pos + BOARD_COLS;
    active_cells[3] = pos + 1 + BOARD_COLS;
}

void spawn_j(int pos) {
    active_cells[0] = pos + 1;
    active_cells[1] = pos + 1 + BOARD_COLS;
    active_cells[2] = pos + BOARD_COLS * 2;
    active_cells[3] = pos + 1 + BOARD_COLS * 2;
}

void spawn_l(int pos) {
    active_cells[0] = pos;
    active_cells[1] = pos + BOARD_COLS;
    active_cells[2] = pos + BOARD_COLS * 2;
    active_cells[3] = pos + 1 + BOARD_COLS * 2;
}

void spawn_z(int pos) {
    active_cells[0] = pos;
    active_cells[1] = pos + 1;
    active_cells[2] = pos + 1 + BOARD_COLS;
    active_cells[3] = pos + 2 + BOARD_COLS;
}

void spawn_s(int pos) {
    active_cells[0] = pos + 1;
    active_cells[1] = pos + 2;
    active_cells[2] = pos + BOARD_COLS;
    active_cells[3] = pos + 1 + BOARD_COLS;
}
