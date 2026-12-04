#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>

#define NUM_BUTTONS      4

/* Muc logic khi nhan (xem ket qua buoc 3.3): GPIO_PIN_RESET = nhan la 0 */
#define BTN_ACTIVE_LEVEL GPIO_PIN_RESET

#define BTN_LONG_TICKS   100   /* 100 x 10 ms = 1 giay: nhan giu */
#define BTN_REPEAT_TICKS 20    /* 20  x 10 ms = 0,2 giay: lap lai khi giu */

void    button_init(void);
void    button_task(void);                  /* task chu ky 10 ms */

uint8_t button_is_pressed(int i);           /* nhan nhanh (<1 s), bao khi tha nut; tu xoa sau khi doc */
uint8_t button_is_long_pressed(int i);      /* giu du 1 s, bao 1 lan */
uint8_t button_is_repeat(int i);            /* giu >= 1 s, bao moi 0,2 s */
void    button_clear_all(void);

#endif /* INC_BUTTON_H_ */
