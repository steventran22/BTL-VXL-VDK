#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

#define FSM_TICK_MS 10U
#define TRAFFIC_TIME_MIN_SECONDS 1U
#define TRAFFIC_TIME_MAX_SECONDS 60U

typedef enum {
    TRAFFIC_RED = 0,
    TRAFFIC_YELLOW,
    TRAFFIC_GREEN
} TrafficSignal;

typedef enum {
    MODE_AUTOMATIC = 0,
    MODE_MANUAL,
    MODE_TUNING,
    MODE_COUNT
} OperatingMode;

extern uint16_t traffic_red_seconds;
extern uint16_t traffic_green_seconds;
extern uint16_t traffic_yellow_seconds;
extern OperatingMode current_mode;

void Traffic_SetSignals(TrafficSignal route1, TrafficSignal route2);
void LCD_ShowMenu(const char *line1, const char *line2);

#endif
