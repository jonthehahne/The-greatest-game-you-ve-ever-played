#include "game.h"
#include "movement.h"

void convert_active(unsigned char color) {
    for (int i = 0; i<4; i++) {
        cells[active_cells[i]].color = color;
        active_cells[i] = 0;
    }
}


