#define CELLS 10 * 24

// Board:
// px 110-220 (WIDTH = 100px)
// px 0-240   (HEIGHT = 240px)
// Cells: 10x10 px

#define CELL_SIZE 10
#define BOARD_X 110
#define BOARD_Y 0
#define BOARD_COLS 10
#define BOARD_ROWS 24

#define PIECE_LOCK_TIME 500

struct Cell {
    unsigned char color;
};

extern struct Cell cells[CELLS];
extern int active_cells[4];
extern int score;
extern int game_over;

extern unsigned char active_piece_color;

enum Piece {
    T,
    I,
    O,
    J,
    L,
    Z,
    S
};

extern enum Piece active_piece;

void initialize_gamestate();
void draw_curr_state();
void game_loop();
void draw_score();
