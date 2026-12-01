#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define MAX_TIMERS 10
#define TIMER_TICK 10  // 10 ms

extern int timer_flag[MAX_TIMERS];

void setTimer(int index, int duration_ms);
void timerRun(void);
void Timer_ResetAll(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
