#include "traffic_light.h"
#include "main.h"

static TrafficColor_t current[3] = {TL_OFF, TL_OFF, TL_OFF};   /* chi so 1, 2 */

static const uint8_t color_code[4] = {
    TL_CODE_OFF,    /* TL_OFF   */
    TL_CODE_RED,    /* TL_RED   */
    TL_CODE_GREEN,  /* TL_GREEN */
    TL_CODE_AMBER   /* TL_AMBER */
};

static void write_line(int line, TrafficColor_t color) {
    uint8_t code = color_code[color];
    GPIO_PinState a = (code >> 1) & 1 ? GPIO_PIN_SET : GPIO_PIN_RESET;
    GPIO_PinState b = (code & 1)      ? GPIO_PIN_SET : GPIO_PIN_RESET;

    if (line == 1) {
        HAL_GPIO_WritePin(D3_GPIO_Port, D3_Pin, a);
        HAL_GPIO_WritePin(D4_GPIO_Port, D4_Pin, b);
    } else {
        HAL_GPIO_WritePin(D5_GPIO_Port, D5_Pin, a);
        HAL_GPIO_WritePin(D6_GPIO_Port, D6_Pin, b);
    }
    current[line] = color;
}

void traffic_init(void) {
    write_line(1, TL_RED);
    write_line(2, TL_RED);
}

/* Khoa an toan: khong bao gio cho phep 2 tuyen cung Xanh */
void traffic_set(int line, TrafficColor_t color) {
    if (line != 1 && line != 2) return;
    int other = (line == 1) ? 2 : 1;
    if (color == TL_GREEN && current[other] == TL_GREEN) {
        color = TL_RED;
    }
    write_line(line, color);
}

void traffic_set_pair(TrafficColor_t c1, TrafficColor_t c2) {
    if (c1 == TL_GREEN && c2 == TL_GREEN) {
        c1 = TL_RED;
        c2 = TL_RED;
    }
    /* Ghi den khong Xanh truoc de khong bao gio co 2 Xanh trong luc chuyen */
    if (c1 != TL_GREEN) { write_line(1, c1); write_line(2, c2); }
    else                { write_line(2, c2); write_line(1, c1); }
}

TrafficColor_t traffic_get(int line) {
    if (line != 1 && line != 2) return TL_OFF;
    return current[line];
}

void traffic_set_both(TrafficColor_t color) {
    write_line(1, color);
    write_line(2, color);
}
