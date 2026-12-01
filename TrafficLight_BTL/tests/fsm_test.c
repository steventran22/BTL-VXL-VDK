#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "fsm.h"
#include "global.h"
#include "software_timer.h"

static TrafficSignal observed_route1;
static TrafficSignal observed_route2;
static char lcd_line1[17];
static char lcd_line2[17];

void Traffic_SetSignals(TrafficSignal route1, TrafficSignal route2)
{
    assert(!(route1 == TRAFFIC_GREEN && route2 == TRAFFIC_GREEN));
    observed_route1 = route1;
    observed_route2 = route2;
}

void LCD_ShowMenu(const char *line1, const char *line2)
{
    (void)snprintf(lcd_line1, sizeof(lcd_line1), "%s", line1);
    (void)snprintf(lcd_line2, sizeof(lcd_line2), "%s", line2);
}

static void tick_seconds(unsigned int seconds)
{
    unsigned int ticks = seconds * (1000U / FSM_TICK_MS);
    while (ticks-- > 0U) {
        FSM_Tick();
        assert(!(observed_route1 == TRAFFIC_GREEN &&
                 observed_route2 == TRAFFIC_GREEN));
    }
}

int main(void)
{
    traffic_red_seconds = 1U;
    traffic_green_seconds = 1U;
    traffic_yellow_seconds = 1U;
    FSM_Init();
    assert(observed_route1 == TRAFFIC_RED && observed_route2 == TRAFFIC_RED);
    tick_seconds(1U);
    assert(observed_route1 == TRAFFIC_GREEN && observed_route2 == TRAFFIC_RED);
    tick_seconds(1U);
    assert(observed_route1 == TRAFFIC_YELLOW && observed_route2 == TRAFFIC_RED);
    tick_seconds(1U);
    assert(observed_route1 == TRAFFIC_RED && observed_route2 == TRAFFIC_RED);
    tick_seconds(1U);
    assert(observed_route1 == TRAFFIC_RED && observed_route2 == TRAFFIC_GREEN);

    FSM_NextMode();
    assert(FSM_GetMode() == MODE_MANUAL);
    assert(observed_route1 == TRAFFIC_RED && observed_route2 == TRAFFIC_RED);
    tick_seconds(1U);
    assert(observed_route1 == TRAFFIC_GREEN && observed_route2 == TRAFFIC_RED);
    FSM_ManualNextRoute();
    assert(observed_route1 == TRAFFIC_RED && observed_route2 == TRAFFIC_RED);
    tick_seconds(1U);
    assert(observed_route1 == TRAFFIC_RED && observed_route2 == TRAFFIC_GREEN);

    FSM_NextMode();
    assert(FSM_GetMode() == MODE_TUNING);
    assert(observed_route1 == TRAFFIC_RED && observed_route2 == TRAFFIC_RED);
    assert(strcmp(lcd_line1, "TUNE GREEN") == 0);
    FSM_TuningAdjust(1);
    assert(traffic_green_seconds == 2U);
    FSM_TuningSelectNext();
    FSM_TuningAdjust(-1);
    assert(traffic_yellow_seconds == 1U);
    FSM_TuningSelectNext();
    FSM_TuningAdjust(-1);
    assert(traffic_red_seconds == 1U);
    FSM_TuningAdjust(1);
    assert(traffic_red_seconds == 2U);
    for (unsigned int i = 0; i < TRAFFIC_TIME_MAX_SECONDS; i++) {
        FSM_TuningAdjust(1);
    }
    assert(traffic_red_seconds == TRAFFIC_TIME_MAX_SECONDS);
    for (unsigned int i = 0; i < TRAFFIC_TIME_MAX_SECONDS; i++) {
        FSM_TuningAdjust(-1);
    }
    assert(traffic_red_seconds == TRAFFIC_TIME_MIN_SECONDS);

    FSM_NextMode();
    assert(FSM_GetMode() == MODE_AUTOMATIC);
    assert(observed_route1 == TRAFFIC_RED && observed_route2 == TRAFFIC_RED);
    Timer_ResetAll();

    puts("FSM tests passed");
    return 0;
}
