#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

static TuneState_t state;
static int         draft[3];          /* ban nhap: Do, Xanh, Vang (giay) */
static uint8_t     blink_on;
static uint8_t     error_shown;

static void apply_lights(void) {
    static const TrafficColor_t color_of[3] = {TL_RED, TL_GREEN, TL_AMBER};
    TrafficColor_t c = blink_on ? color_of[state] : TL_OFF;

    if (state == TUNE_GREEN && !TUNING_BOTH_GREEN) {
        traffic_set_pair(c, TL_RED);     /* an toan: chi tuyen 1 nhay Xanh */
    } else {
        traffic_set_both(c);             /* ca 2 tuyen cung nhay mau dang chinh */
    }
}

void fsm_tuning_init(void) {
    draft[TUNE_RED]   = time_red;
    draft[TUNE_GREEN] = time_green;
    draft[TUNE_AMBER] = time_amber;
    state       = TUNE_RED;
    blink_on    = 1;
    error_shown = 0;
    setTimer(TIMER_BLINK, 500);
    apply_lights();
}

void fsm_tuning_run(void) {
    if (timer_flag[TIMER_BLINK] == 1) {
        setTimer(TIMER_BLINK, 500);
        blink_on ^= 1;
        apply_lights();
    }

    if (error_shown && timer_flag[TIMER_MSG] == 1) {
        error_shown = 0;
    }

    if (button_is_pressed(BTN_SELECT)) {
        state = (TuneState_t)((state + 1) % 3);
        blink_on = 1;
        setTimer(TIMER_BLINK, 500);
        apply_lights();
    }

    if (button_is_pressed(BTN_INC) || button_is_repeat(BTN_INC)) {
        if (draft[state] < TIME_MAX_S) draft[state]++;       /* gioi han 1..99 */
    }
    if (button_is_pressed(BTN_DEC) || button_is_repeat(BTN_DEC)) {
        if (draft[state] > TIME_MIN_S) draft[state]--;
    }
}

/* Rang buoc: thoi gian Do cua mot tuyen phai bang Xanh + Vang cua tuyen kia */
uint8_t fsm_tuning_confirm(void) {
    if (draft[TUNE_RED] == draft[TUNE_GREEN] + draft[TUNE_AMBER]) {
        time_red   = draft[TUNE_RED];
        time_green = draft[TUNE_GREEN];
        time_amber = draft[TUNE_AMBER];
        return 1;
    }
    error_shown = 1;
    setTimer(TIMER_MSG, 2000);
    return 0;
}

TuneState_t fsm_tuning_get_state(void)         { return state; }
int         fsm_tuning_get_value(TuneState_t w){ return draft[w]; }
uint8_t     fsm_tuning_has_error(void)         { return error_shown; }
