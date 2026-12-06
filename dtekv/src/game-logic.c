//Auth. Jonathan
#include "game.h"
#include "pieces.h"
#include "graphics.h"

#define START_TICKS 25
#define MIN_TICKS 3
#define LINES_PER_LEVEL 10

int lines_cleared = 0;
int level = 0;

int current_gravity_ticks(void) {
    int t = START_TICKS - level * 2;
    return (t < MIN_TICKS) ? MIN_TICKS : t;
}

void add_cleared_lines(int n) {
    lines_cleared += n;
    level = lines_cleared / LINES_PER_LEVEL;
}

void reset_difficulty(void) {
    lines_cleared = 0;
    level = 0;
}

int is_occupied(int pos) {
    if (cells[pos].color != BG_COLOR)
        return 1;
    return 0;
}

void piece_lock(unsigned char color) {
    for (int i = 0; i < 4; i++) {
        cells[active_piece.cell[i]].color = color;
        int cell_row = active_piece.cell[i] / BOARD_COLS;
        if (cell_row <= 3) game_over = 1;

        active_piece.cell[i] = CELLS;
    }
}

int is_row_complete(int row) {
    for (int x = 0; x < BOARD_COLS; x++)
        if (is_occupied(x + row * BOARD_COLS) == 0)
            return 0;
    return 1;
}

void clear_row(int row) {
    for (int i = row * BOARD_COLS + 9; i >= BOARD_COLS; i--)
        cells[i].color = cells[i - BOARD_COLS].color;
    for (int x = 0; x < BOARD_COLS; x++) cells[x].color = BG_COLOR;
}

void clear_completed_rows() {
    int rows_cleared = 0;
    for (int row = 0; row < BOARD_ROWS; row++) {
        if (is_row_complete(row) == 1) {
            clear_row(row);
            rows_cleared++;
        }
    }

    add_cleared_lines(rows_cleared);

    switch (rows_cleared) {
        case 0:
            break;
        case 1:
            score += 100;
            break;
        case 2:
            score += 300;
            break;
        case 3:
            score += 500;
            break;
        case 4:
            score += 800;
            break;
    }
}
