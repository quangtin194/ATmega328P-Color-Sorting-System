#ifndef __MOTOR_H__
#define __MOTOR_H__

// === Lib & defines ===
#include <avr/io.h>
#include <stdint.h>

// === Variables ====


// === Functions ====
void Motor_init(void);
void Motor_start(void);
void Motor_stop(void);
void Motor_set_speed(uint8_t speed);

#endif