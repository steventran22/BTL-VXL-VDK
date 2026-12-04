#include "fsm_manual.h"
#include "global.h"
#include "button.h"
#include "traffic_light.h"

static ManualState_t state;

static void enter_state(ManualState_t s) {
    state = s;
    switch (state) {
        case MAN_ALL_RED: traffic_set_pair(TL_RED,   TL_RED);   break;
        case MAN_R1_G2:   traffic_set_pair(TL_RED,   TL_GREEN); break;
        case MAN_R1_A2:   traffic_set_pair(TL_RED,   TL_AMBER); break;
        case MAN_G1_R2:   traffic_set_pair(TL_GREEN, TL_RED);   break;
        case MAN_A1_R2:   traffic_set_pair(TL_AMBER, TL_RED);   break;
        default: break;
    }
}

void fsm_manual_init(void) {
    enter_state(MAN_ALL_RED);
}

/* Chi cho phep di theo thu tu an toan Xanh -> Vang -> Do cua tung tuyen */
void fsm_manual_run(void) {
    if (!button_is_pressed(BTN_SELECT)) return;

    switch (state) {
        case MAN_ALL_RED: enter_state(MAN_R1_G2); break;
        case MAN_R1_G2:   enter_state(MAN_R1_A2); break;
        case MAN_R1_A2:   enter_state(MAN_G1_R2); break;
        case MAN_G1_R2:   enter_state(MAN_A1_R2); break;
        case MAN_A1_R2:   enter_state(MAN_R1_G2); break;
        default:          enter_state(MAN_ALL_RED); break;
    }
}

ManualState_t fsm_manual_get_state(void) { return state; }
