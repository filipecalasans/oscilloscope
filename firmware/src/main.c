
#include "multitask.h"
#include "leds.h"

#include <stdint.h>

bool blink_led() {
    static bool run_led = true;
    for (int i = LED3_RED; i < LED_COUNT; i++) {
        led_set_enabled(i, run_led);
    }
    run_led = !run_led;
    return true;
}

int main() {
    
    leds_init();
    init_multitask();

    add_task(3, blink_led, 500);

    while(1) {
        run_scheduler();
    }
    return 0;
}
