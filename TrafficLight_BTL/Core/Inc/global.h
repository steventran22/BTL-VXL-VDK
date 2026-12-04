#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

/* Che do hoat dong cua he thong (may trang thai cap cao nhat) */
typedef enum {
    MODE_CLEARANCE = 0,   /* dang chuyen che do: giai phong nga tu cho an toan */
    MODE_AUTO,
    MODE_MANUAL,
    MODE_TUNING
} Mode_t;

extern Mode_t mode;

/* Thoi gian den (don vi: giay). Rang buoc hop le: time_red == time_green + time_amber */
extern int time_red;
extern int time_green;
extern int time_amber;

#define TIME_MIN_S      1
#define TIME_MAX_S      99
#define DEFAULT_RED_S   5
#define DEFAULT_GREEN_S 3
#define DEFAULT_AMBER_S 2

/* Chi so software timer (xem software_timer.h) */
#define TIMER_SEC       0   /* nhip 1 giay cua fsm_automatic          */
#define TIMER_BLINK     1   /* nhap nhay den khi chinh thoi gian       */
#define TIMER_MSG       2   /* thoi gian hien thong bao loi tren LCD   */
#define TIMER_CLEAR     3   /* thoi gian giai phong khi doi che do     */

/* Chi so nut nhan (xem button.h) */
#define BTN_MODE        0   /* D7  : doi che do / xac nhan             */
#define BTN_SELECT      1   /* D8  : chuyen trang thai / chon tham so  */
#define BTN_INC         2   /* D9  : tang                              */
#define BTN_DEC         3   /* D10 : giam                              */

void global_init(void);

#endif /* INC_GLOBAL_H_ */
