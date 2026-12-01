#include "fsm_tuning.h"

#include <stdio.h>

#include "global.h"
#include "software_timer.h"

static uint8_t selected_value;

static uint16_t *selected_time(void)
{
    switch (selected_value) {
    case 0U:
        return &traffic_green_seconds;
    case 1U:
        return &traffic_yellow_seconds;
    default:
        return &traffic_red_seconds;
    }
}

static void show_tuning_menu(void)
{
    char first_line[17];
    char second_line[17];
    const char *name = selected_value == 0U ? "GREEN" :
                       selected_value == 1U ? "YELLOW" : "RED";

    (void)snprintf(first_line, sizeof(first_line), "TUNE %s", name);
    (void)snprintf(second_line, sizeof(second_line), "TIME: %u sec",
                   (unsigned int)*selected_time());
    LCD_ShowMenu(first_line, second_line);
}

void FSM_Tuning_Init(void)
{
    selected_value = 0U;
    Traffic_SetSignals(TRAFFIC_RED, TRAFFIC_RED);
    setTimer(0, 0);
    show_tuning_menu();
}

void FSM_Tuning_Tick(void)
{
}

void FSM_Tuning_SelectNext(void)
{
    selected_value = (uint8_t)((selected_value + 1U) % 3U);
    show_tuning_menu();
}

void FSM_Tuning_Adjust(int8_t delta)
{
    uint16_t *value = selected_time();

    if (delta > 0 && *value < TRAFFIC_TIME_MAX_SECONDS) {
        ++*value;
    } else if (delta < 0 && *value > TRAFFIC_TIME_MIN_SECONDS) {
        --*value;
    }
    show_tuning_menu();
}
