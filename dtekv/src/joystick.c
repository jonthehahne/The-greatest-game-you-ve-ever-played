//Auth. Cristopher
#include "joystick.h"

#define GPIO_DATA (*(volatile unsigned int*)0x040000e0)
#define GPIO_DIR (*(volatile unsigned int*)0x040000e4)

#define JOY_MASK (JOY_LEFT | JOY_RIGHT | JOY_DOWN | JOY_UP | JOY_MID | JOY_RST)

static unsigned int prev = 0;

void joy_init(void) {
    GPIO_DIR &= ~JOY_MASK;  // inputs
    prev = joy_read();
}

unsigned int joy_read(void) {
    return ~GPIO_DATA & JOY_MASK;  // active-low: 1 = pressed
}

unsigned int joy_pressed(void) {
    unsigned int now = joy_read();
    unsigned int edges = now & ~prev;
    prev = now;
    return edges;
}
