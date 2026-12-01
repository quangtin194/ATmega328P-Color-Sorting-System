#include "driver/button.h"
#include "hal/gpio.h"

// === ISR functions ====
ISR(INT0_vect) {
}

ISR(INT1_vect) {
}

// === User functions ====
void Button_init(void) {
    GPIO_init(GPIO_PORT_C, UP_BUTTON, INPUT_PULLUP);
    GPIO_init(GPIO_PORT_C, DOWN_BUTTON, INPUT_PULLUP);
    GPIO_init(GPIO_PORT_D, MODE_BUTTON, INPUT_PULLUP);
    GPIO_init(GPIO_PORT_D, ENTER_STOP_BUTTON, INPUT_PULLUP);

    EXTI_init(EXTI_INT0, FALLING);
    EXTI_init(EXTI_INT1, FALLING);
    EXTI_disable(EXTI_INT1);

    sei();
}

void Button_mode_enable(void) {
    EXTI_enable(EXTI_INT1);
}

void Button_mode_disable(void) {
    EXTI_disable(EXTI_INT1);
}

void Button_UorD(void) {

}
