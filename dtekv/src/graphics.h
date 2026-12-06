// 8-bit color format, red and green defined at 0 through 7 and blue defined at 0 through 3
#define RGB(r, g, b) ((((r) & 7) << 5) | (((g) & 7) << 2) | ((b) & 3))

#define VGA_WIDTH 320
#define VGA_HEIGHT 240

void draw_pixel(int x, int y, unsigned char color);
void draw_rect(int x, int y, int w, int h, unsigned char color);

static unsigned char BORDER_COLOR = RGB(4, 4, 0);

static unsigned char BG_COLOR = RGB(7, 7, 0);

static const unsigned char PIECE_COLORS[10] = {
    RGB(7, 0, 0),  // red
    RGB(7, 0, 3),  // magenta
    RGB(4, 0, 3),  // purple
    RGB(0, 1, 2),  // blue
    RGB(7, 3, 0),  // orange
    RGB(0, 4, 2),  // teal
    RGB(0, 3, 0),  // green
    RGB(0, 7, 0),  // supah green
    RGB(3, 1, 0),  // brown
    RGB(7, 7, 3),  // white
};

static const int COLORS_AMOUNT = sizeof(PIECE_COLORS);
