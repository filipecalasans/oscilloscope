#ifndef _LEDS_H_
#define _LEDS_H_

#include <stdbool.h>

typedef enum {
    LED3_RED = 0,      // PE9  - Red
    LED4_BLUE,         // PE8  - Blue
    LED5_ORANGE,       // PE10 - Orange
    LED6_GREEN,        // PE15 - Green
    LED7_GREEN,        // PE11 - Green
    LED8_ORANGE,       // PE14 - Orange
    LED9_BLUE,         // PE12 - Blue
    LED10_RED,         // PE13 - Red
    LED_COUNT
} led_t;

void leds_init(void);
void led_set_enabled(led_t led, bool enabled);

#endif // _LEDS_H_
