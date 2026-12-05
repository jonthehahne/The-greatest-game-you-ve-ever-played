#include <unistd.h>

#include "graphics.h"
extern void delay(int);

// Empty interrupt handler
void handle_interrupt(unsigned _irq) {}

int main() {
    for (int i = 0; i < 320; i++) {
        for (int j = 0; j < 240; j++) {
            draw_pixel(i, j, RGB(0, 0, 0));
        }
    }

    while (1) {
        for (int i = 0; i < 320; i++) {
            for (int j = 0; j < 240; j++) {
                draw_pixel(i, j, RGB(i, j, i + j));
                delay(1);
            }
        }
    }
}
