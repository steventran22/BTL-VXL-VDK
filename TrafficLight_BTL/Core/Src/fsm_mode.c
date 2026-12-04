#include "fsm_mode.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

static Mode_t  target_mode = MODE_AUTO;
static uint8_t clear_phase = 0;      /* 0: dang Vang, 1: ca 2 tuyen Do */

static void enter_mode(Mode_t m) {
    mode = m;
    switch (m) {
        case MODE_AUTO:   fsm_automatic_init(); break;
        case MODE_MANUAL: fsm_manual_init();    break;
        case MODE_TUNING: fsm_tuning_init();    break;
        default: break;
    }
    button_clear_all();
}

/* Giai phong nga tu: Xanh -> Vang (giu Vang dang co), sau do ca 2 tuyen Do */
static void begin_clearance(Mode_t next) {
    uint8_t need_amber = 0;
    mode = MODE_CLEARANCE;
    target_mode = next;

    for (int line = 1; line <= 2; line++) {
        TrafficColor_t c = traffic_get(line);
        if (c == TL_GREEN) { traffic_set(line, TL_AMBER); need_amber = 1; }
        else if (c == TL_AMBER) { need_amber = 1; }
    }

    if (need_amber) {
        clear_phase = 0;
        setTimer(TIMER_CLEAR, CLEAR_AMBER_MS);
    } else {
        traffic_set_pair(TL_RED, TL_RED);
        clear_phase = 1;
        setTimer(TIMER_CLEAR, CLEAR_RED_MS);
    }
}

void fsm_mode_init(void) {
    begin_clearance(MODE_AUTO);
}

void fsm_mode_request(Mode_t next_mode) {
    if (mode == MODE_CLEARANCE) return;       /* dang chuyen, bo qua yeu cau them */
    begin_clearance(next_mode);
}

void fsm_mode_run(void) {
    switch (mode) {
        case MODE_CLEARANCE:
            if (timer_flag[TIMER_CLEAR] == 1) {
                if (clear_phase == 0) {
                    traffic_set_pair(TL_RED, TL_RED);
                    clear_phase = 1;
                    setTimer(TIMER_CLEAR, CLEAR_RED_MS);
                } else {
                    enter_mode(target_mode);
                }
            }
            break;

        case MODE_AUTO:
            if (button_is_pressed(BTN_MODE)) fsm_mode_request(MODE_MANUAL);
            else                             fsm_automatic_run();
            break;

        case MODE_MANUAL:
            if (button_is_pressed(BTN_MODE)) fsm_mode_request(MODE_TUNING);
            else                             fsm_manual_run();
            break;

        case MODE_TUNING:
            if (button_is_long_pressed(BTN_MODE)) {            /* giu MODE >= 1 s: huy, bo gia tri nhap */
                fsm_mode_request(MODE_AUTO);
            } else if (button_is_pressed(BTN_MODE)) {          /* nhan MODE: xac nhan */
                if (fsm_tuning_confirm()) fsm_mode_request(MODE_AUTO);
            } else {
                fsm_tuning_run();
            }
            break;

        default:
            fsm_mode_request(MODE_AUTO);
            break;
    }
    button_clear_all();     /* bo cac su kien nut khong duoc che do hien tai dung */
}
