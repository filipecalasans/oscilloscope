
#include "multitask.h"

#include <stdbool.h>
#include <stdint.h>

#include "stm32f30x.h"

#ifndef NULL
#define NULL 0
#endif

#define MAX_TASK 32

static task_descriptor_t tasks[MAX_TASK] = {0};
static volatile uint32_t tick_count = 0;

extern uint32_t SystemCoreClock;

void init_multitask() {
    /* Setup SysTick Timer for 1 msec interrupts.
     * SysTick_Config() configures:
     * - The SysTick Reload register with value passed as function parameter.
     * - Configure the SysTick IRQ priority to the lowest value (0x0F).
     * - Reset the SysTick Counter register.
     * - Configure the SysTick Counter clock source to be Core Clock Source (HCLK).
     * - Enable the SysTick Interrupt.
     * - Start the SysTick Counter.
     *
     * Formula: Reload Value = SysTick Counter Clock (Hz) x Desired Time base (s)
     * For 1ms: SystemCoreClock / 1000
     */
    if (SysTick_Config(SystemCoreClock / 1000)) {
        /* Capture error - should not happen unless SystemCoreClock / 1000 > 0xFFFFFF */
        while (1);
    }
}

bool add_task(int index, task_t task, uint32_t period_ms) {
    if (index >= MAX_TASK || task == NULL) {
        return false;
    }
    tasks[index].handler = task;
    tasks[index].period_ms = period_ms;
    tasks[index].next_run_tick = tick_count + period_ms;
    tasks[index].enabled = true;
    return true;
}

void run_scheduler(void) {
    uint32_t current_tick = tick_count;

    for (int i = 0; i < MAX_TASK; i++) {
        if (tasks[i].handler != NULL && tasks[i].enabled) {
            // Check if it's time to run this task
            if ((int32_t)(current_tick - tasks[i].next_run_tick) >= 0) {
                // Execute the task
                bool continue_running = tasks[i].handler();

                // If task returns false, disable it (one-shot task)
                if (!continue_running) {
                    tasks[i].enabled = false;
                } else if (tasks[i].period_ms > 0) {
                    // Schedule next run (prevents drift)
                    tasks[i].next_run_tick += tasks[i].period_ms;
                } else {
                    // Period of 0 means run as fast as possible
                    tasks[i].next_run_tick = current_tick;
                }
            }
        }
    }
}

bool set_task_enabled(int index, bool enabled) {
    if (index >= MAX_TASK || tasks[index].handler == NULL) {
        return false;
    }
    tasks[index].enabled = enabled;
    return true;
}

/**
 * @brief SysTick interrupt handler - called every 1ms
 * Only increments the global tick counter
 */
void SysTick_Handler(void) {
    tick_count++;
}