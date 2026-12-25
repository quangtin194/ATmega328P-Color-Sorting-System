#ifndef _GPIO_H
#define _GPIO_H

// === Lib & defines ===
#include <stdint.h>

typedef enum {
    GPIO_PORT_B, 
    GPIO_PORT_C, 
    GPIO_PORT_D
} GPIO_port_type_t;

typedef enum {
    INPUT, 
    INPUT_PULLUP, 
    OUTPUT
} GPIO_mode_t;

typedef enum {
    GPIO_LOW, 
    GPIO_HIGH
} GPIO_level_t;

typedef enum {
    EXTI_INT0, 
    EXTI_INT1
} EXTI_type_t;

typedef enum {
    LOW, 
    ANY_CHANGE, 
    FALLING, 
    RISING
} EXTI_trigger_t;

// === Functions ====
void GPIO_init(GPIO_port_type_t gpio_port, uint8_t gpio_pin, GPIO_mode_t mode);
uint8_t GPIO_read_pin(GPIO_port_type_t gpio_port, uint8_t gpio_pin);
void GPIO_write_pin(GPIO_port_type_t gpio_port, uint8_t gpio_pin, GPIO_level_t data_out);

void EXTI_init(EXTI_type_t type, EXTI_trigger_t trigger);
void EXTI_enable(EXTI_type_t type);
void EXTI_disable(EXTI_type_t type);

#endif