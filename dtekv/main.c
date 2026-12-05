#include "graphics.h"
extern void delay(int);

// Empty interrupt handler
void handle_interrupt(unsigned _irq) {}

int main() {
    draw_rect(0, 0, 320, 240, RGB(0, 0, 0));

    while (1) {
        draw_rect(110, 0, 110, 240, RGB(7, 7, 0));
    }
}
