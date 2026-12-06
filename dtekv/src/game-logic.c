#include "game.h"
#include "graphics.h"

int is_occupied(int pos) {
    if (cells[pos].color != RGB(7, 7, 0))
        return 1;
    return 0;
}

void piece_lock(unsigned char color) {
    for (int i = 0; i<4; i++) {
        cells[active_cells[i]].color = color;
        active_cells[i] = CELLS;
    }
}

int is_row_complete(int row) {
    for (int x = 0; x < BOARD_COLS; x++) 
        if (is_occupied(x + row * BOARD_COLS) == 0) 
            return 0;
    return 1;
}

void clear_row(int row) {
    for (int i = row * BOARD_COLS - 1; i >= BOARD_COLS; i--)
        cells[i].color = cells[i - BOARD_COLS].color; 
    for (int x = 0; x < BOARD_COLS; x++) cells[x].color = RGB(7,7,0);
}

void clear_completed_rows() {
    for (int row = 0; row < BOARD_ROWS; row++)
        if (is_row_complete(row) == 1) clear_row(row);
}




