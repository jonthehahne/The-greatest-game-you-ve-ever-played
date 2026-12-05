#include "game.h"
#include "graphics.h"
#include "joystick.h"
#include "rng.h"
extern void delay(int);

// Empty interrupt handler
void handle_interrupt(unsigned _irq) {}

#define POLL_MS 20
#define GRAVITY_TICKS 25  // 25 * 20 ms = one drop every 500 ms

int main() {
    joy_init();
    rng_wait_for_start();  // can now use: while (!(joy_read() & JOY_MID)) { rng_pos++ ... }
    initialize_gamestate();

    int ticks = 0;
    while (1) {
        unsigned int p = joy_pressed();

        // if (p & JOY_LEFT) move(-1, 0);
        // if (p & JOY_RIGHT) move(1, 0);
        // if (p & (JOY_UP | JOY_MID)) rotate();

        ticks++;
        int limit = (joy_read() & JOY_DOWN) ? 2 : GRAVITY_TICKS;  // holding down = fast drop
        if (ticks >= limit) {
            ticks = 0;
            //    if (!try_move(0, 1))
            //          lock_piece_and_spawn();
        }

        draw_curr_state();
        delay(POLL_MS);
    }
}
