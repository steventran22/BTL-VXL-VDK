#include "fsm_manual.h"

#include "global.h"
#include "software_timer.h"

static uint8_t selected_route;
static uint8_t transition_pending;

void FSM_Manual_Init(void)
{
    selected_route = 0U;
    transition_pending = 1U;
    Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_RED);
    setTimer(0, (int)traffic_red_seconds * 1000);
}

void FSM_Manual_Tick(void)
{
    if (transition_pending != 0U && timer_flag[0] != 0) {
        transition_pending = 0U;
        if (selected_route == 0U) {
            Traffic_SetSignals(TRAFFIC_GREEN, TRAFFIC_RED);
        } else {
            Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_GREEN);
        }
        setTimer(0, 0);
    }
}

void FSM_Manual_NextRoute(void)
{
    selected_route ^= 1U;
    transition_pending = 1U;
    Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_RED);
    setTimer(0, (int)traffic_red_seconds * 1000);
}
