#include "game.h"
#include "graphics.h"
extern void delay(int);

// Empty interrupt handler
void handle_interrupt(unsigned _irq) {}

int main() {
    initialize_gamestate();

    while (1) {
        draw_curr_state();
    }
}
