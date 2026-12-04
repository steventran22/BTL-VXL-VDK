#include "button.h"
#include "main.h"

static GPIO_TypeDef *const btn_port[NUM_BUTTONS] = {
    D7_GPIO_Port, D8_GPIO_Port, D9_GPIO_Port, D10_GPIO_Port
};
static const uint16_t btn_pin[NUM_BUTTONS] = {
    D7_Pin, D8_Pin, D9_Pin, D10_Pin
};

static uint8_t  sample[NUM_BUTTONS][3];   /* 3 lan doc lien tiep de chong doi */
static uint8_t  stable[NUM_BUTTONS];      /* 1 = dang nhan (da on dinh)       */
static uint32_t hold[NUM_BUTTONS];        /* so tick da giu                   */
static uint8_t  ev_press[NUM_BUTTONS];
static uint8_t  ev_long[NUM_BUTTONS];
static uint8_t  ev_repeat[NUM_BUTTONS];

void button_init(void) {
    GPIO_InitTypeDef gpio = {0};
    gpio.Mode  = GPIO_MODE_INPUT;
    /* Keo len/xuong noi bo de chan khong bi troi noi */
    gpio.Pull  = (BTN_ACTIVE_LEVEL == GPIO_PIN_RESET) ? GPIO_PULLUP : GPIO_PULLDOWN;
    for (int i = 0; i < NUM_BUTTONS; i++) {
        gpio.Pin = btn_pin[i];
        HAL_GPIO_Init(btn_port[i], &gpio);
        sample[i][0] = sample[i][1] = sample[i][2] = 0;
        stable[i] = 0;
        hold[i] = 0;
    }
    button_clear_all();
}

void button_task(void) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        uint8_t raw = (HAL_GPIO_ReadPin(btn_port[i], btn_pin[i]) == BTN_ACTIVE_LEVEL) ? 1 : 0;

        sample[i][0] = sample[i][1];
        sample[i][1] = sample[i][2];
        sample[i][2] = raw;

        if (sample[i][0] == sample[i][1] && sample[i][1] == sample[i][2]
            && stable[i] != raw) {
            stable[i] = raw;
            if (!raw) {                         /* vua tha nut */
                if (hold[i] < BTN_LONG_TICKS) ev_press[i] = 1;
                hold[i] = 0;
            }
        }

        if (stable[i]) {
            hold[i]++;
            if (hold[i] == BTN_LONG_TICKS) {
                ev_long[i] = 1;
                ev_repeat[i] = 1;
            } else if (hold[i] > BTN_LONG_TICKS
                       && ((hold[i] - BTN_LONG_TICKS) % BTN_REPEAT_TICKS) == 0) {
                ev_repeat[i] = 1;
            }
        }
    }
}

static uint8_t take(uint8_t *flag) {
    uint8_t v = *flag;
    *flag = 0;
    return v;
}

uint8_t button_is_pressed(int i)      { return (i >= 0 && i < NUM_BUTTONS) ? take(&ev_press[i])  : 0; }
uint8_t button_is_long_pressed(int i) { return (i >= 0 && i < NUM_BUTTONS) ? take(&ev_long[i])   : 0; }
uint8_t button_is_repeat(int i)       { return (i >= 0 && i < NUM_BUTTONS) ? take(&ev_repeat[i]): 0; }

void button_clear_all(void) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        ev_press[i] = ev_long[i] = ev_repeat[i] = 0;
    }
}
