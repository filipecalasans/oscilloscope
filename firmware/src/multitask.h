#ifndef _MULTI_TASK_H_
#define _MULTI_TASK_H_

#include <stdint.h>
#include <stdbool.h>

typedef bool (*task_t)(void);

typedef struct {
    task_t handler;              // Task function
    uint32_t period_ms;          // Execution period in milliseconds
    uint32_t next_run_tick;      // Next scheduled execution tick
    bool enabled;                // Task enable/disable flag
} task_descriptor_t; 

void init_multitask();
bool add_task(int index, task_t task, uint32_t period_ms);
void run_scheduler(void);
bool set_task_enabled(int index, bool enabled);

#endif // _MUTI_TASK_H_
