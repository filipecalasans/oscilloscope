#include "leds.h"

#include "stm32f30x.h"
#include "stm32f30x_gpio.h"
#include "stm32f30x_rcc.h"

// LED GPIO pin mapping on Port E
static const uint16_t led_pins[8] = {
    GPIO_Pin_9,   // LED3_RED    - PE9  - Red
    GPIO_Pin_8,   // LED4_BLUE   - PE8  - Blue
    GPIO_Pin_10,  // LED5_ORANGE - PE10 - Orange
    GPIO_Pin_15,  // LED6_GREEN  - PE15 - Green
    GPIO_Pin_11,  // LED7_GREEN  - PE11 - Green
    GPIO_Pin_14,  // LED8_ORANGE - PE14 - Orange
    GPIO_Pin_12,  // LED9_BLUE   - PE12 - Blue
    GPIO_Pin_13   // LED10_RED   - PE13 - Red
};

void leds_init(void) {
    GPIO_InitTypeDef GPIO_InitStructure;

    // Enable GPIOE clock
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOE, ENABLE);

    // Configure all LED pins as push-pull outputs at 50MHz
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 |
                                  GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13 |
                                  GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    // Turn off all LEDs initially
    GPIO_ResetBits(GPIOE, GPIO_InitStructure.GPIO_Pin);
}

void led_set_enabled(led_t led, bool enabled) {
    if (led >= LED_COUNT) {
        return;
    }

    if (enabled) {
        GPIO_SetBits(GPIOE, led_pins[led]);
    } else {
        GPIO_ResetBits(GPIOE, led_pins[led]);
    }
}
