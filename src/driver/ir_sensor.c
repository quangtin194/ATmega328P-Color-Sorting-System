#include "driver/ir_sensor.h"
#include "hal/gpio.h"
#include <avr/io.h>

// === User functions ====
void IR_sensor_init(void) {
    GPIO_init(GPIO_PORT_D, PD7, INPUT_PULLUP);
}

uint8_t IR_sensor_detect(void) {
    return GPIO_read_pin(GPIO_PORT_D, PD7) == GPIO_LOW;
}
