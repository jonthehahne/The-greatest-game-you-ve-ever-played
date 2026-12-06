//Auth. Cris
#include "game-logic.h"
#include "game.h"
#include "graphics.h"
#include "joystick.h"
#include "movement.h"
#include "rng.h"
#include "rotation.h"
extern void delay(int);

// Empty interrupt handler
void handle_interrupt(unsigned _irq) {}

#define POLL_MS 20

int main() {
    joy_init();
    rng_wait_for_start();
    initialize_gamestate();

    int ticks = 0;
    while (1) {
        unsigned int p = joy_pressed();
        if (p & JOY_RST) initialize_gamestate();

        if (!game_over) {
            if (p & JOY_LEFT) move_left();
            if (p & JOY_RIGHT) move_right();
            if (p & JOY_MID) rotate_left();
            if (p & JOY_UP) rotate_right();
        }

        // if (p & (JOY_UP | JOY_MID)) rotate_left();

        ticks++;
        int gravity = current_gravity_ticks();
        int limit = (joy_read() & JOY_DOWN) ? 2 : gravity;
        if (limit > gravity) limit = gravity;  // soft drop can't be slower than gravity

        if (ticks >= limit) {
            ticks = 0;

            if (!game_over) {
                game_loop();
            } else {
                draw_score();
            }
        }

        draw_curr_state();
        delay(POLL_MS);
    }
}
