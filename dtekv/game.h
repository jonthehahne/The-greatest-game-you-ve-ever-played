#define CELLS 10 * 24

// Board:
// px 110-220 (WIDTH = 100px)
// px 0-240   (HEIGHT = 240px)
// Cells: 10x10 px

// color (7,7,0) (yellow) means empty
struct Cell {
    unsigned char color;
};

extern struct Cell cells[CELLS];

void initialize_gamestate();
void draw_curr_state();
