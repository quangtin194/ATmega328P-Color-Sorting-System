#include "driver/button.h"
#include "hal/gpio.h"
#include <avr/interrupt.h>
#include <util/delay.h>

// === Private defines ===
#define DEBOUNCE_MS      20

// === User functions ====
void Button_init(void) {
    GPIO_init(GPIO_PORT_C, UP_BUTTON, INPUT_PULLUP);
    GPIO_init(GPIO_PORT_C, DOWN_BUTTON, INPUT_PULLUP);
    GPIO_init(GPIO_PORT_D, MODE_BUTTON, INPUT_PULLUP);
    GPIO_init(GPIO_PORT_D, ENTER_STOP_BUTTON, INPUT_PULLUP);

    EXTI_init(EXTI_INT0, FALLING);
    EXTI_init(EXTI_INT1, FALLING);
    EXTI_disable(EXTI_INT0);

    sei();
}

void Button_mode_enable(void) {
    EXTI_enable(EXTI_INT0);
}

void Button_mode_disable(void) {
    EXTI_disable(EXTI_INT0);
}

Button_UD_t Button_UorD(void) {
    if (GPIO_read_pin(GPIO_PORT_C, UP_BUTTON) == GPIO_LOW) {
        _delay_ms(DEBOUNCE_MS);
        while (GPIO_read_pin(GPIO_PORT_C, UP_BUTTON) == GPIO_LOW);
        _delay_ms(DEBOUNCE_MS);
        return PRESS_UP;
    }
    if (GPIO_read_pin(GPIO_PORT_C, DOWN_BUTTON) == GPIO_LOW) {
        _delay_ms(DEBOUNCE_MS);
        while (GPIO_read_pin(GPIO_PORT_C, DOWN_BUTTON) == GPIO_LOW);
        _delay_ms(DEBOUNCE_MS);
        return PRESS_DOWN;
    }
    return PRESS_NONE;
}
