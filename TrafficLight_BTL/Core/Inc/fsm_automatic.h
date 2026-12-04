#ifndef INC_FSM_AUTOMATIC_H_
#define INC_FSM_AUTOMATIC_H_

typedef enum {
    AUTO_R1_G2 = 0,   /* tuyen 1 Do,   tuyen 2 Xanh */
    AUTO_R1_A2,       /* tuyen 1 Do,   tuyen 2 Vang */
    AUTO_G1_R2,       /* tuyen 1 Xanh, tuyen 2 Do   */
    AUTO_A1_R2        /* tuyen 1 Vang, tuyen 2 Do   */
} AutoState_t;

void        fsm_automatic_init(void);              /* vao che do tu dong: luon bat dau o AUTO_R1_G2 */
void        fsm_automatic_run(void);               /* goi moi 10 ms */
AutoState_t fsm_automatic_get_state(void);
int         fsm_automatic_get_remain(int line);    /* so giay con lai truoc khi tuyen doi mau */

#endif /* INC_FSM_AUTOMATIC_H_ */
