#ifndef __IR_SENSOR_H__
#define __IR_SENSOR_H__

// === Lib & defines ===
#include <avr/io.h>
#include <stdint.h>

// === Variables ====


// === Functions ====
void IR_sensor_init(void);
uint8_t IR_sensor_detect(void);

#endif