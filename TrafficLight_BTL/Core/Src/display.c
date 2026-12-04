#include "display.h"
#include "global.h"
#include "lcd.h"
#include "dht20.h"
#include "traffic_light.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include <stdio.h>

static char color_char(TrafficColor_t c) {
    switch (c) {
        case TL_RED:   return 'R';
        case TL_GREEN: return 'G';
        case TL_AMBER: return 'A';
        default:       return '-';
    }
}

static const char *color_name(TrafficColor_t c) {
    switch (c) {
        case TL_RED:   return "RED";
        case TL_GREEN: return "GRN";
        case TL_AMBER: return "AMB";
        default:       return "OFF";
    }
}

static void put_param(char *dst, char name, int value, int selected) {
    dst[0] = selected ? '[' : ' ';
    dst[1] = name;
    dst[2] = (char)('0' + (value / 10) % 10);
    dst[3] = (char)('0' + value % 10);
    dst[4] = selected ? ']' : ' ';
}

void display_task(void) {
    char env[24];
    char l1[48];
    char l2[24];
    const char *name = "";

    /* Nhiet do / do am tu DHT20 (dung so nguyen, khong dung printf so thuc) */
    if (dht20_is_valid()) {
        int t = dht20_get_temp_x10();
        int a = (t < 0) ? -t : t;
        snprintf(env, sizeof(env), "%s%d.%dC %d%%", (t < 0) ? "-" : "", a / 10, a % 10, dht20_get_hum());
    } else {
        snprintf(env, sizeof(env), "--.-C --%%");
    }

    switch (mode) {
        case MODE_AUTO:
            name = "AUTO";
            snprintf(l2, sizeof(l2), "L1:%c%02d L2:%c%02d",
                     color_char(traffic_get(1)), fsm_automatic_get_remain(1),
                     color_char(traffic_get(2)), fsm_automatic_get_remain(2));
            break;

        case MODE_MANUAL:
            name = "MANUAL";
            snprintf(l2, sizeof(l2), "L1:%s L2:%s",
                     color_name(traffic_get(1)), color_name(traffic_get(2)));
            break;

        case MODE_TUNING:
            name = "TUNING";
            if (fsm_tuning_has_error()) {
                snprintf(l2, sizeof(l2), "ERR: R != G + A");
            } else {
                TuneState_t sel = fsm_tuning_get_state();
                for (int i = 0; i < 16; i++) l2[i] = ' ';
                put_param(&l2[0],  'R', fsm_tuning_get_value(TUNE_RED),   sel == TUNE_RED);
                put_param(&l2[5],  'G', fsm_tuning_get_value(TUNE_GREEN), sel == TUNE_GREEN);
                put_param(&l2[10], 'A', fsm_tuning_get_value(TUNE_AMBER), sel == TUNE_AMBER);
                l2[15] = '\0';
            }
            break;

        default:
            name = "SWITCH";
            snprintf(l2, sizeof(l2), "Please wait...");
            break;
    }

    snprintf(l1, sizeof(l1), "%-6s %s", name, env);
    lcd_put_line(0, l1);
    lcd_put_line(1, l2);
}
