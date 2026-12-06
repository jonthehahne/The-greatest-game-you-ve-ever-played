#include "game-logic.h"
#include "game.h"
#include "graphics.h"
#include "joystick.h"
#include "movement.h"
#include "rng.h"
extern void delay(int);

// Empty interrupt handler
void handle_interrupt(unsigned _irq) {}

#define POLL_MS 20
#define GRAVITY_TICKS 15  // 25 * 20 ms = one drop every 500 ms

int main() {
    joy_init();
    rng_wait_for_start();
    initialize_gamestate();

    int ticks = 0;
    while (1) {
        unsigned int p = joy_pressed();

        if (p & JOY_LEFT) move_left();
        if (p & JOY_RIGHT) move_right();
        // if (p & (JOY_UP | JOY_MID)) rotate();

        ticks++;
        int limit = (joy_read() & JOY_DOWN) ? 2 : GRAVITY_TICKS;  // holding down = fast drop
        if (ticks >= limit) {
            ticks = 0;

            game_loop();
            if (soft_drop() == 0) piece_lock(PIECE_COLORS[rng_range(8)]);
        }

        draw_curr_state();
        delay(POLL_MS);
    }
}
