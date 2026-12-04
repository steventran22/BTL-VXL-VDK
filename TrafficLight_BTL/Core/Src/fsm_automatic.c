#include "fsm_automatic.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"

static AutoState_t state;
static int         remain;      /* giay con lai cua trang thai hien tai */

static void enter_state(AutoState_t s) {
    state = s;
    switch (state) {
        case AUTO_R1_G2: traffic_set_pair(TL_RED,   TL_GREEN); remain = time_green; break;
        case AUTO_R1_A2: traffic_set_pair(TL_RED,   TL_AMBER); remain = time_amber; break;
        case AUTO_G1_R2: traffic_set_pair(TL_GREEN, TL_RED);   remain = time_green; break;
        case AUTO_A1_R2: traffic_set_pair(TL_AMBER, TL_RED);   remain = time_amber; break;
        default: break;
    }
}

void fsm_automatic_init(void) {
    enter_state(AUTO_R1_G2);
    setTimer(TIMER_SEC, 1000);
}

void fsm_automatic_run(void) {
    if (timer_flag[TIMER_SEC] != 1) return;
    setTimer(TIMER_SEC, 1000);                 /* tick 1 giay tiep theo */

    if (remain > 0) remain--;
    if (remain > 0) return;

    switch (state) {
        case AUTO_R1_G2: enter_state(AUTO_R1_A2); break;
        case AUTO_R1_A2: enter_state(AUTO_G1_R2); break;
        case AUTO_G1_R2: enter_state(AUTO_A1_R2); break;
        case AUTO_A1_R2: enter_state(AUTO_R1_G2); break;
        default:         enter_state(AUTO_R1_G2); break;
    }
}

AutoState_t fsm_automatic_get_state(void) { return state; }

/* Thoi gian con lai = thoi gian con lai den luc DOI MAU cua tuyen do.
 * Do thoi gian Do = Xanh + Vang nen tuyen Do con them thoi gian Vang cua tuyen kia. */
int fsm_automatic_get_remain(int line) {
    switch (state) {
        case AUTO_R1_G2: return (line == 1) ? remain + time_amber : remain;
        case AUTO_G1_R2: return (line == 1) ? remain : remain + time_amber;
        default:         return remain;
    }
}
