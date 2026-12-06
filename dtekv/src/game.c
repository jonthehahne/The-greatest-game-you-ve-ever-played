#include "game.h"

#include "game-logic.h"
#include "graphics.h"
#include "movement.h"
#include "rng.h"
// #include "movement.h"
#include "spawning.h"

// testing/hardcoded scenarios
#include "test_create.h"

struct Cell cells[CELLS];

int active_cells[4] = {0};
int score = 0;
unsigned char active_piece_color = '0';

int tothepowof(int x, int y) {
    int product = 1;

    for (int i = 0; i < y; i++) {
        product *= x;
    }

    return product;
}

// display_number [0-6]
// value [0-9]
#define DISPLAY_REG 0x04000050
void set_board_displays(int value) {
    int display_value = 0;

    for (int i = 0; i < 6; i++) {
        volatile int* display_ptr = (volatile int*)(DISPLAY_REG + i * 0x10);
        int digit = (value % tothepowof(10, i + 1)) / tothepowof(10, i);

        switch (digit) {
            case 0:
                display_value = 192;
                break;  // 11000000
            case 1:
                display_value = 249;
                break;  // 11111001
            case 2:
                display_value = 164;
                break;  // 10100100
            case 3:
                display_value = 176;
                break;  // 10110000
            case 4:
                display_value = 153;
                break;  // 10011001
            case 5:
                display_value = 146;
                break;  // 10010010
            case 6:
                display_value = 130;
                break;  // 10000010
            case 7:
                display_value = 248;
                break;  // 11111000
            case 8:
                display_value = 128;
                break;  // 10000000
            case 9:
                display_value = 152;
                break;  // 10011000
            default:
                display_value = 255;
                break;
        };

        *display_ptr = display_value;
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

    // DEATH CEILING
    draw_rect(BOARD_X, BOARD_Y + CELL_SIZE * 4 - 1, BOARD_COLS * CELL_SIZE, 1, RGB(7, 0, 0));

    for (int i = 0; i < CELLS; i++) cells[i].color = BG_COLOR;

    active_piece_color = PIECE_COLORS[rng_range(COLORS_AMOUNT)];
    spawn_piece(rng_range(7));
}

void draw_cell(int cell_id, unsigned char color) {
    int cell_x = cell_id % BOARD_COLS;
    int cell_y = cell_id / BOARD_COLS;

    int x = BOARD_X + CELL_SIZE * cell_x;
    int y = BOARD_Y + CELL_SIZE * cell_y;

    // Only the fill, inset by 1 px so the background shows through as the border
    draw_rect(x + 1, y + 1, CELL_SIZE - 2, CELL_SIZE - 2, color);
}

// bit 1
// score % 2
// bit 2
// score / 2 % 2
// bit 3
// score / 4 % 2
// etc
// bit n
// score / 2^n % 2
void draw_score() {
    int start_x = BOARD_X * 2 + CELL_SIZE;
    int start_y = CELL_SIZE;

    for (int i = 0; i < 20; i++) {
        int is_bit_lit = (score / tothepowof(2, i)) % 2;
        unsigned char bit_color = RGB(7, 7, 3 - 3 * is_bit_lit);  // yellow if lit, white if not

        draw_rect(start_x, start_y + (CELL_SIZE + 1) * i, CELL_SIZE, CELL_SIZE, bit_color);
    }

    set_board_displays(score);
}

void draw_curr_state() {
    for (int i = 0; i < CELLS; i++) {
        int skip = 0;

        for (int j = 0; j < 4; j++) {
            draw_cell(active_cells[j], active_piece_color);
            int active_id = active_cells[j];
            if (active_id == i) skip = 1;
        }

        if (skip) continue;

        draw_cell(i, cells[i].color);
    }
}

void game_loop() {
    if (soft_drop() == 0) {
        piece_lock(active_piece_color);
        clear_completed_rows();
        draw_score();
        active_piece_color = PIECE_COLORS[rng_range(COLORS_AMOUNT)];
        spawn_piece(rng_range(7));
    }
}
