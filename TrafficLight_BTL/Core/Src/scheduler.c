#include "scheduler.h"
#include "main.h"   /* __get_PRIMASK / __disable_irq (CMSIS) */

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count = 0;
static uint32_t next_task_id = 1;

void SCH_Init(void) {
    SCH_count = 0;
    next_task_id = 1;
}

/* Goi trong ngat Timer 10ms -> Do phuc tap O(1) */
void SCH_Update(void) {
    if (SCH_count == 0) return;

    if (SCH_tasks_G[0].Delay > 0) {
        SCH_tasks_G[0].Delay--;
    }
    if (SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

/* Chen task moi giu danh sach sap xep theo Delay tuong doi -> O(n) */
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (SCH_count >= SCH_MAX_TASKS || pFunction == 0) {
        return NO_TASK_ID;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();               /* SCH_Update (ngat) cung doc/ghi mang task */

    uint32_t pos = 0;
    uint32_t sum_delay = 0;

    while (pos < SCH_count && (sum_delay + SCH_tasks_G[pos].Delay) <= DELAY) {
        sum_delay += SCH_tasks_G[pos].Delay;
        pos++;
    }

    for (uint32_t i = SCH_count; i > pos; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    uint32_t new_delay = DELAY - sum_delay;
    SCH_tasks_G[pos].pTask  = pFunction;
    SCH_tasks_G[pos].Delay  = new_delay;
    SCH_tasks_G[pos].Period = PERIOD;
    SCH_tasks_G[pos].RunMe  = (pos == 0 && new_delay == 0) ? 1 : 0;
    SCH_tasks_G[pos].TaskID = next_task_id++;

    SCH_count++;

    if (pos + 1 < SCH_count) {
        SCH_tasks_G[pos + 1].Delay -= new_delay;
    }

    uint32_t id = SCH_tasks_G[pos].TaskID;
    __set_PRIMASK(primask);
    return id;
}

/* Xoa task bat ky theo ID va cong don Delay cho task ke tiep -> O(n) */
uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (SCH_count == 0 || taskID == NO_TASK_ID) return 0;

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint32_t pos = 0;
    while (pos < SCH_count && SCH_tasks_G[pos].TaskID != taskID) {
        pos++;
    }
    if (pos == SCH_count) {
        __set_PRIMASK(primask);
        return 0;
    }

    if (pos + 1 < SCH_count) {
        SCH_tasks_G[pos + 1].Delay += SCH_tasks_G[pos].Delay;
    }

    for (uint32_t i = pos; i < SCH_count - 1; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }

    SCH_count--;
    __set_PRIMASK(primask);
    return 1;
}

/* Goi trong while(1) */
void SCH_Dispatch_Tasks(void) {
    while (SCH_count > 0 && SCH_tasks_G[0].RunMe > 0) {
        void (*pTask)(void) = SCH_tasks_G[0].pTask;
        uint32_t period     = SCH_tasks_G[0].Period;
        uint32_t id         = SCH_tasks_G[0].TaskID;

        SCH_Delete_Task(id);

        if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
            SCH_tasks_G[0].RunMe = 1;
        }

        if (pTask != 0) {
            (*pTask)();
        }

        if (period > 0) {
            SCH_Add_Task(pTask, period, period);
        }
    }
}
