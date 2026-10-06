#ifndef __SERVO_H__
#define __SERVO_H__

// === Lib & defines ===
#include <avr/io.h>
#include <stdint.h>

// === Variables ====


// === Functions ====
void Servo_init(void);
void Servo_start(void);
void Servo_stop(void);
void Servo_set_angle_A(uint8_t angle);
void Servo_set_angle_B(uint8_t angle);

#endif