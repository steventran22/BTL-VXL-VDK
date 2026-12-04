#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include <stdint.h>

#define TUNING_BOTH_GREEN 1

typedef enum {
    TUNE_RED = 0,
    TUNE_GREEN,
    TUNE_AMBER
} TuneState_t;

void        fsm_tuning_init(void);        /* sao chep thoi gian hien tai vao ban nhap */
void        fsm_tuning_run(void);         /* goi moi 10 ms */
uint8_t     fsm_tuning_confirm(void);     /* 1 = hop le va da luu; 0 = khong hop le (hien loi) */

TuneState_t fsm_tuning_get_state(void);
int         fsm_tuning_get_value(TuneState_t which);
uint8_t     fsm_tuning_has_error(void);

#endif /* INC_FSM_TUNING_H_ */
