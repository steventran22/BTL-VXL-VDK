#ifndef INC_FSM_MANUAL_H_
#define INC_FSM_MANUAL_H_

typedef enum {
    MAN_ALL_RED = 0,  /* vua vao che do bang tay: ca 2 tuyen Do */
    MAN_R1_G2,
    MAN_R1_A2,
    MAN_G1_R2,
    MAN_A1_R2
} ManualState_t;

void          fsm_manual_init(void);
void          fsm_manual_run(void);      /* goi moi 10 ms; nut SELECT chuyen sang trang thai ke tiep */
ManualState_t fsm_manual_get_state(void);

#endif /* INC_FSM_MANUAL_H_ */
