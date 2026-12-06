//Auth. Cristopher
#include "rng.h"

#include "joystick.h"

static unsigned int rng_pos = 0;

// Spins until MID is pressed, so the starting position depends on human timing
void rng_wait_for_start(void) {
    while (!(joy_read() & JOY_MID)) {
        rng_pos++;
        if (rng_pos >= RNG_LEN)
            rng_pos = 0;
    }

    // Wait for release so this same press doesn't also count as a rotate in the game
    while (joy_read() & JOY_MID) {
    }
    joy_pressed();
}

int rng(void) {
    int d = digits[rng_pos] - '0';
    rng_pos++;
    if (rng_pos >= RNG_LEN)
        rng_pos = 0;
    return d;
}

int rng_range(int n) {
    int limit = 10 - (10 % n);  // e.g. n = 7 -> accept 0..6 only
    int d;
    do {
        d = rng();
    } while (d >= limit);
    return d % n;
}
