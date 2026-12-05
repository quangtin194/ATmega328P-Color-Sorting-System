#include "driver/mortor.h"
#include <avr/io.h>

// === User functions ====
void Motor_init(void) {
    TCCR0A = 0x23;                     // Fast PWM, enable OCR0B as output
    DDRD |= (1 << PD5);                // Config Output for OCR0B

    OCR0A = 0xFF;
    OCR0B = 0x00;

    TCCR0B = 0x08;
}

void Motor_start(void) {
    TCCR0B |= (1 << CS00) | (1 << CS01);  // Start Timer with Prescaler 64
}

void Motor_stop(void) {
    TCCR0B &= ~((1 << CS00) | (1 << CS01));  // Stop Timer
}

void Motor_set_speed(uint8_t speed) {
    OCR0B = speed;
}