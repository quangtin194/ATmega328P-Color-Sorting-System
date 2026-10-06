#include "driver/ir_sensor.h"

// === User functions ====
void IR_sensor_init(void) {
    DDRD &= ~(1 << PD7);
    PIND |= (1 << PD7);
}

uint8_t IR_sensor_detect(void) {
    return (PIND & (1 << PD7)) ? 1 : 0;
}