#include "game.h"

void spawn_t(int pos) {
    active_cells[0] = pos + 1;
    active_cells[1] = pos + 10;
    active_cells[2] = pos + 11;
    active_cells[3] = pos + 12;
}

void spawn_i(int pos) {
    active_cells[0] = pos;
    active_cells[1] = pos + 10;
    active_cells[2] = pos + 20;
    active_cells[3] = pos + 30;
}

void spawn_o(int pos) {
    active_cells[0] = pos;
    active_cells[1] = pos + 1;
    active_cells[2] = pos + 10;
    active_cells[3] = pos + 11;
}

void spawn_j(int pos) {
    active_cells[0] = pos + 1;
    active_cells[1] = pos + 11;
    active_cells[2] = pos + 20;
    active_cells[3] = pos + 21;
}

void spawn_l(int pos) {
    active_cells[0] = pos;
    active_cells[1] = pos + 10;
    active_cells[2] = pos + 20;
    active_cells[3] = pos + 21;
}

void spawn_z(int pos) {
    active_cells[0] = pos;
    active_cells[1] = pos + 1;
    active_cells[2] = pos + 11;
    active_cells[3] = pos + 12;
}

void spawn_s(int pos) {
    active_cells[0] = pos + 1;
    active_cells[1] = pos + 2;
    active_cells[2] = pos + 10;
    active_cells[3] = pos + 11;
}
