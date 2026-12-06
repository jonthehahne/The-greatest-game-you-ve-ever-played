#include "game.h"
#include "game-logic.h"
#include "movement.h"
#include "rng.h"

#include "graphics.h"
// #include "movement.h"
#include "spawning.h"

// testing/hardcoded scenarios
#include "test_create.h"

struct Cell cells[CELLS];

int active_cells[4] = {0};

// struct PieceColor active_piece_color = Pie RGB(0,0,3);


// game loop
void game_loop() {
    if (soft_drop() == 0) {
        piece_lock(active_piece_color);
        clear_completed_rows();
        active_piece_color = PIECE_COLORS[rng_range(9)];
        spawn_piece(rng_range(7));
    }
}

void spawn_piece(int p) {
    if (p == 0) spawn_t(3);
    if (p == 1) spawn_i(3);
    if (p == 2) spawn_o(4);
    if (p == 3) spawn_j(3);
    if (p == 4) spawn_l(3);
    if (p == 5) spawn_z(3);
    if (p == 6) spawn_s(3);
}


void initialize_gamestate() {
    // Clear entire screen
    draw_rect(0, 0, VGA_WIDTH, VGA_HEIGHT, RGB(0, 0, 0));

    // Cell borders get drawn by filling the screen and then only filling parts of the cells
    draw_rect(BOARD_X, BOARD_Y, BOARD_COLS * CELL_SIZE, BOARD_ROWS * CELL_SIZE, BORDER_COLOR);

    // PieceTracker
    active_piece_color = PIECE_COLORS[rng_range(9)];
    spawn_piece(rng_range(7));

    for (int i = 0; i < CELLS; i++)
        cells[i].color = BG_COLOR;
    // DEATH CEILING
    draw_rect(BOARD_X, BOARD_Y + CELL_SIZE * 4 - 1, BOARD_COLS * CELL_SIZE, 1, RGB(7, 0, 0));

    for (int i = 0; i < CELLS; i++)
        cells[i]
            .color = RGB(7, 7, 0);

    spawn_o(0);
}

void draw_cell(int cell_id, unsigned char color) {
    int cell_x = cell_id % BOARD_COLS;
    int cell_y = cell_id / BOARD_COLS;

    int x = BOARD_X + CELL_SIZE * cell_x;
    int y = BOARD_Y + CELL_SIZE * cell_y;

    // Only the fill, inset by 1 px so the background shows through as the border
    draw_rect(x + 1, y + 1, CELL_SIZE - 2, CELL_SIZE - 2, color);
}

void draw_curr_state() {
    for (int i = 0; i < CELLS; i++) {
        int skip = 0;

        for (int j = 0; j < 4; j++) {
            draw_cell(active_cells[j], PIECE_COLORS[1]);
            int active_id = active_cells[j];
            if (active_id == i) skip = 1;
        }

        if (skip) continue;

        draw_cell(i, cells[i].color);
    }
}
