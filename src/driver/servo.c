#include "driver/servo.h"
#include "hal/timer.h"

// === Private defines ===
#define SERVO_TOP       4999
#define SERVO_MIN_COUNT 249
#define SERVO_90_COUNT  250

// === User functions ====
void Servo_init(void) {
    Timer_PWM_init(TIMER1, SERVO_TOP);
    Timer_PWM_set_compare(TIMER1, TIMER_CH_A, SERVO_MIN_COUNT);
    Timer_PWM_set_compare(TIMER1, TIMER_CH_B, SERVO_MIN_COUNT);
}

void Servo_start(void) {
    Timer_start(TIMER1);
}

void Servo_stop(void) {
    Timer_stop(TIMER1);
}

void Servo_set_angle_A(uint8_t angle) {
    Timer_PWM_set_compare(TIMER1, TIMER_CH_A, SERVO_MIN_COUNT + (uint32_t)angle * SERVO_90_COUNT / 90);
}

void Servo_set_angle_B(uint8_t angle) {
    Timer_PWM_set_compare(TIMER1, TIMER_CH_B, SERVO_MIN_COUNT + (uint32_t)angle * SERVO_90_COUNT / 90);
}
