#include "movement.h"

#include "game.h"
#include "graphics.h"

int active_cells[4] = {0};

void spawn_active() {
    active_cells[0] = 2;
    active_cells[1] = 3;
    active_cells[2] = 4;
    active_cells[3] = 14;
}

int is_occupied(int pos) {
    if (cells[pos].color != RGB(7, 7, 0))
        return 1;
    return 0;
}

int is_down_legal() {
    for (int i = 0; i < 4; i++)
        if (active_cells[i] > 229 || is_occupied(active_cells[i] + 10) == 1)
            return 0;
    return 1;
}

int is_right_legal() {
    for (int i = 0; i < 4; i++)
        if (active_cells[i] % 10 == 9 || is_occupied(active_cells[i] + 1) == 1)
            return 0;
    return 1;
}

int is_left_legal() {
    for (int i = 0; i < 4; i++)
        if (active_cells[i] % 10 == 0 || is_occupied(active_cells[i] - 1) == 1)
            return 0;
    return 1;
}

int soft_drop() {
    if (is_down_legal() == 1) {
        for (int i = 0; i < 4; i++)
            active_cells[i] = active_cells[i] + 10;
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
