//Auth. Cristopher
#include "game.h"

#include "game-logic.h"
#include "graphics.h"
#include "movement.h"
#include "rng.h"
// #include "movement.h"
#include "pieces.h"
#include "spawning.h"

// testing/hardcoded scenarios
#include "test_create.h"

struct Cell cells[CELLS];

int score = 0;
int game_over = 0;

int tothepowof(int x, int y) {
    int product = 1;

    for (int i = 0; i < y; i++) {
        product *= x;
    }

    return product;
}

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

        unsigned char bit_color;
        if (!game_over) {
            bit_color = RGB(7, 7, 3 - 3 * is_bit_lit);  // yellow if lit, white if not
        } else {
            bit_color = RGB(7, 0, 0);
        }

        draw_rect(start_x, start_y + (CELL_SIZE + 1) * i, CELL_SIZE, CELL_SIZE, bit_color);
    }

    set_board_displays(score);
}

void initialize_gamestate() {
    // Clear entire screen
    draw_rect(0, 0, VGA_WIDTH, VGA_HEIGHT, RGB(0, 0, 0));

    // Cell borders get drawn by filling the screen and then only filling parts of the cells
    draw_rect(BOARD_X, BOARD_Y, BOARD_COLS * CELL_SIZE, BOARD_ROWS * CELL_SIZE, BORDER_COLOR);

    // DEATH CEILING
    draw_rect(BOARD_X, BOARD_Y + CELL_SIZE * 4 - 1, BOARD_COLS * CELL_SIZE, 1, RGB(7, 0, 0));

    for (int i = 0; i < CELLS; i++) cells[i].color = BG_COLOR;

    game_over = 0;
    score = 0;
    reset_difficulty();
    draw_score();

    active_piece.color = PIECE_COLORS[rng_range(COLORS_AMOUNT)];
    spawn_piece(rng_range(7));
}

int max(int a, int b) {
    if (a>=b) {
        return a;
    }
    return b;
}
int min(int a, int b) {
    if (a<=b) {
        return a;
    }
    return b;
}

unsigned char modify_rgb(unsigned char color, int r, int g, int b) {
    int r_c = color >> 5;
    int g_c = (color >> 2) & 7;
    int b_c = color & 3;

    return RGB(min(max(r_c + r, 0), 7), min(max(g_c + g, 0), 7), min(max(b_c + b, 0), 3));
}

void draw_cell(int cell_id, unsigned char color) {
    int cell_x = cell_id % BOARD_COLS;
    int cell_y = cell_id / BOARD_COLS;

    int x = BOARD_X + CELL_SIZE * cell_x;
    int y = BOARD_Y + CELL_SIZE * cell_y;

    // Only the fill, inset by 1 px so the background shows through as the border
    unsigned char top = modify_rgb(color, 1, 1, 1);
    unsigned char center = modify_rgb(color, -1, -1, -1);
    unsigned char side = color;
    unsigned char bottom = modify_rgb(color, -2, -2, -2);

    draw_rect(x + 2, y + 1, CELL_SIZE - 4, 1, top);
    draw_rect(x + 2, y + 2, CELL_SIZE - 4, CELL_SIZE - 4, center);
    draw_rect(x + 1, y + 1, 1, CELL_SIZE - 2, side);
    draw_rect(x + 2 + CELL_SIZE - 2, y + 1, 1, CELL_SIZE - 2, side);
    draw_rect(x + 1, y + 2 + CELL_SIZE - 2, CELL_SIZE - 2, 1, bottom);
}

void draw_curr_state() {
    for (int i = 0; i < CELLS; i++) {
        int skip = 0;

        for (int j = 0; j < 4; j++) {
            draw_cell(active_piece.cell[j], active_piece.color);
            int active_id = active_piece.cell[j];
            if (active_id == i) skip = 1;
        }

        if (skip) continue;

        draw_cell(i, cells[i].color);
    }
}

void game_loop() {
    if (soft_drop() == 0) {
        piece_lock(active_piece.color);
        clear_completed_rows();
        draw_score();
        active_piece.color = PIECE_COLORS[rng_range(COLORS_AMOUNT)];
        if (!game_over) spawn_piece(rng_range(7));
    }
}
