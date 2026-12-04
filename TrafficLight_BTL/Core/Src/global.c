#include "global.h"

Mode_t mode = MODE_CLEARANCE;

int time_red   = DEFAULT_RED_S;
int time_green = DEFAULT_GREEN_S;
int time_amber = DEFAULT_AMBER_S;

void global_init(void) {
    mode       = MODE_CLEARANCE;
    time_red   = DEFAULT_RED_S;
    time_green = DEFAULT_GREEN_S;
    time_amber = DEFAULT_AMBER_S;
}
