#ifndef __SERVO_H__
#define __SERVO_H__

// === Lib & defines ===
#include <avr/io.h>
#include <avr/io43u32x.h>
#include <stdint.h>

// === Variables ====


// === Functions ====
void Servo_init(void);
void Servo_set_angle(uint8_t angle);

#endif