#include "software_timer.h"

int timer_counter[MAX_TIMERS] = {0};
int timer_flag[MAX_TIMERS]    = {0};

void setTimer(int index, int duration_ms) {
    if (index < 0 || index >= MAX_TIMERS) return;
    if (duration_ms < 0) duration_ms = 0;
    timer_counter[index] = duration_ms / TIMER_TICK;
    timer_flag[index]    = 0;
}

void timerRun(void) {
    for (int i = 0; i < MAX_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) {
                timer_flag[i] = 1;
            }
        }
    }
}

void Timer_ResetAll(void) {
    for (int i = 0; i < MAX_TIMERS; i++) {
        timer_counter[i] = 0;
        timer_flag[i] = 0;
    }
}
