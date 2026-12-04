#ifndef INC_FSM_MODE_H_
#define INC_FSM_MODE_H_

#include "global.h"

#define CLEAR_AMBER_MS  2000   /* den dang Xanh -> Vang trong 2 s truoc khi doi che do */
#define CLEAR_RED_MS    1000   /* ca 2 tuyen Do trong 1 s roi moi vao che do moi        */

void fsm_mode_init(void);                 /* bat dau o MODE_CLEARANCE roi vao MODE_AUTO */
void fsm_mode_run(void);                  /* task chu ky 10 ms: chay may trang thai cua che do hien tai */
void fsm_mode_request(Mode_t next_mode);  /* yeu cau doi che do (qua buoc giai phong nga tu) */

#endif /* INC_FSM_MODE_H_ */
