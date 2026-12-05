#include "driver/servo.h"
#include <avr/io.h>

// === User functions ====
void Servo_init(void) {
    TCCR1A = 0xA2;                     // Fast PWM 14, enable OCR1A/B as output
    DDRB |= (1 << PB1) | (1 << PB2);   // Config Output for OCR1A/B

    ICR1H = 0x13;   // 4999 => 50Hz
    ICR1L = 0x87; 

    // 0 degree in Init
    OCR1AH = 0x00;
    OCR1AL = 0xF9;
    OCR1BH = 0x00;
    OCR1BL = 0xF9;
    
    TCCR1B = 0x18;
}

void Servo_start(void) {
    TCCR1B |= (1 << CS10) | (1 << CS11);  // Start Timer with Prescaler 64
}

void Servo_stop(void) {
    TCCR1B &= ~((1 << CS10) | (1 << CS11));  // Stop Timer
}

void Servo_set_angle_A(uint8_t angle) {
    uint16_t compare_count = (uint16_t)((angle*250)/90 + 250 - 1);
    OCR1AL = compare_count & 0xFF;
    OCR1AH = (compare_count >> 8) & 0xFF;
}

void Servo_set_angle_B(uint8_t angle) {
    uint16_t compare_count = (uint16_t)((angle*250)/90 + 250 - 1);
    OCR1BL = compare_count & 0xFF;
    OCR1BH = (compare_count >> 8) & 0xFF;
}