#include "fsm_automatic.h"

#include "global.h"
#include "software_timer.h"

enum {
    AUTO_ROUTE1_GREEN = 0,
    AUTO_ROUTE1_YELLOW,
    AUTO_ALL_RED_TO_ROUTE2,
    AUTO_ROUTE2_GREEN,
    AUTO_ROUTE2_YELLOW,
    AUTO_ALL_RED_TO_ROUTE1
};

static uint8_t state;

static void enter_state(uint8_t next_state)
{
    state = next_state;
    switch (state) {
    case AUTO_ROUTE1_GREEN:
        Traffic_SetSignals(TRAFFIC_GREEN, TRAFFIC_RED);
        setTimer(0, (int)traffic_green_seconds * 1000);
        break;
    case AUTO_ROUTE1_YELLOW:
        Traffic_SetSignals(TRAFFIC_YELLOW, TRAFFIC_RED);
        setTimer(0, (int)traffic_yellow_seconds * 1000);
        break;
    case AUTO_ALL_RED_TO_ROUTE2:
        Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_RED);
        setTimer(0, (int)traffic_red_seconds * 1000);
        break;
    case AUTO_ROUTE2_GREEN:
        Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_GREEN);
        setTimer(0, (int)traffic_green_seconds * 1000);
        break;
    case AUTO_ROUTE2_YELLOW:
        Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_YELLOW);
        setTimer(0, (int)traffic_yellow_seconds * 1000);
        break;
    default:
        state = AUTO_ALL_RED_TO_ROUTE1;
        Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_RED);
        setTimer(0, (int)traffic_red_seconds * 1000);
        break;
    }
}

void FSM_Automatic_Init(void)
{
    enter_state(AUTO_ALL_RED_TO_ROUTE1);
}

void FSM_Automatic_Tick(void)
{
    if (timer_flag[0] == 0) {
        return;
    }

    switch (state) {
    case AUTO_ROUTE1_GREEN:
        enter_state(AUTO_ROUTE1_YELLOW);
        break;
    case AUTO_ROUTE1_YELLOW:
        enter_state(AUTO_ALL_RED_TO_ROUTE2);
        break;
    case AUTO_ALL_RED_TO_ROUTE2:
        enter_state(AUTO_ROUTE2_GREEN);
        break;
    case AUTO_ROUTE2_GREEN:
        enter_state(AUTO_ROUTE2_YELLOW);
        break;
    case AUTO_ROUTE2_YELLOW:
        enter_state(AUTO_ALL_RED_TO_ROUTE1);
        break;
    default:
        enter_state(AUTO_ROUTE1_GREEN);
        break;
    }
}
