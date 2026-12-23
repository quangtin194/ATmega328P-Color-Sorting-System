#include "driver/mortor.h"
#include "hal/timer.h"

// === User functions ====
void Motor_init(void) {
    Timer_PWM_init(TIMER0, 0xFF);
    Timer_PWM_set_compare(TIMER0, TIMER_CH_B, 0);
}

void Motor_start(void) {
    Timer_start(TIMER0);
}

void Motor_stop(void) {
    Timer_stop(TIMER0);
}

void Motor_set_speed(uint8_t speed) {
    Timer_PWM_set_compare(TIMER0, TIMER_CH_B, speed);
}
