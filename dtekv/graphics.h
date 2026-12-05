// 8-bit color format, red and green defined at 0 through 7 and blue defined at 0 through 3
#define RGB(r, g, b) ((((r) & 7) << 5) | (((g) & 7) << 2) | ((b) & 3))

#define VGA_WIDTH 320
#define VGA_HEIGHT 240

void draw_pixel(int x, int y, unsigned char color);
void draw_rect(int x, int y, int w, int h, unsigned char color);

static const unsigned char BORDER_COLOR = RGB(4, 4, 0);
