#include "fsm.h"

#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "global.h"
#include "software_timer.h"

static void start_mode(OperatingMode mode)
{
    Timer_ResetAll();
    current_mode = mode;

    switch (current_mode) {
    case MODE_AUTOMATIC:
        LCD_ShowMenu("MODE: AUTOMATIC", "Route cycle");
        FSM_Automatic_Init();
        break;
    case MODE_MANUAL:
        LCD_ShowMenu("MODE: MANUAL", "Button: next road");
        FSM_Manual_Init();
        break;
    case MODE_TUNING:
        FSM_Tuning_Init();
        break;
    default:
        current_mode = MODE_AUTOMATIC;
        LCD_ShowMenu("MODE: AUTOMATIC", "Route cycle");
        FSM_Automatic_Init();
        break;
    }
}

void FSM_Init(void)
{
    Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_RED);
    start_mode(MODE_AUTOMATIC);
}

void FSM_Tick(void)
{
    timerRun();
    switch (current_mode) {
    case MODE_AUTOMATIC:
        FSM_Automatic_Tick();
        break;
    case MODE_MANUAL:
        FSM_Manual_Tick();
        break;
    case MODE_TUNING:
        FSM_Tuning_Tick();
        break;
    default:
        start_mode(MODE_AUTOMATIC);
        break;
    }
}

void FSM_NextMode(void)
{
    OperatingMode next = (OperatingMode)((current_mode + 1) % MODE_COUNT);

    Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_RED);
    start_mode(next);
}

void FSM_ManualNextRoute(void)
{
    if (current_mode == MODE_MANUAL) {
        FSM_Manual_NextRoute();
    }
}

void FSM_TuningSelectNext(void)
{
    if (current_mode == MODE_TUNING) {
        FSM_Tuning_SelectNext();
    }
}

void FSM_TuningAdjust(int8_t delta)
{
    if (current_mode == MODE_TUNING && (delta == -1 || delta == 1)) {
        FSM_Tuning_Adjust(delta);
    }
}

OperatingMode FSM_GetMode(void)
{
    return current_mode;
}
