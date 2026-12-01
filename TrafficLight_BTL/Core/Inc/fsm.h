#ifndef INC_FSM_H_
#define INC_FSM_H_

#include "global.h"

void FSM_Init(void);
void FSM_Tick(void);
void FSM_NextMode(void);
void FSM_ManualNextRoute(void);
void FSM_TuningSelectNext(void);
void FSM_TuningAdjust(int8_t delta);
OperatingMode FSM_GetMode(void);

#endif
