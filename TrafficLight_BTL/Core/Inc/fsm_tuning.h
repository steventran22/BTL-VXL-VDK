#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include <stdint.h>

void FSM_Tuning_Init(void);
void FSM_Tuning_Tick(void);
void FSM_Tuning_SelectNext(void);
void FSM_Tuning_Adjust(int8_t delta);

#endif
