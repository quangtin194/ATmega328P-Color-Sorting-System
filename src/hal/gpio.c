#include "hal/gpio.h"
#include "hal/bit_utils.h"
#include <avr/io.h>

void GPIO_init(GPIO_port_type_t gpio_port, uint8_t gpio_pin, GPIO_mode_t mode) {
    volatile uint8_t *ddr;
    volatile uint8_t *port;

    switch (gpio_port) {
        case GPIO_PORT_B:
            ddr = &DDRB; port = &PORTB;
            break;
        case GPIO_PORT_C:
            ddr = &DDRC; port = &PORTC;
            break;
        case GPIO_PORT_D:
            ddr = &DDRD; port = &PORTD;
            break;
        default:
            return;
    }

    CLEAR_BIT(*ddr, gpio_pin);
    CLEAR_BIT(*port, gpio_pin);
    if (mode == INPUT_PULLUP) SET_BIT(*port, gpio_pin);
    else if (mode == OUTPUT) {
        SET_BIT(*ddr, gpio_pin);
        CLEAR_BIT(*port, gpio_pin);
    }
}

uint8_t GPIO_read_pin(GPIO_port_type_t gpio_port, uint8_t gpio_pin) {
    volatile uint8_t *pin;

    switch (gpio_port) {
        case GPIO_PORT_B: pin = &PINB; break;
        case GPIO_PORT_C: pin = &PINC; break;
        case GPIO_PORT_D: pin = &PIND; break;
        default: return GPIO_LOW;
    }
    return READ_BIT(*pin, gpio_pin);
}

void GPIO_write_pin(GPIO_port_type_t gpio_port, uint8_t gpio_pin, GPIO_level_t data_out) {
    volatile uint8_t *port;

    switch (gpio_port) {
        case GPIO_PORT_B: port = &PORTB; break;
        case GPIO_PORT_C: port = &PORTC; break;
        case GPIO_PORT_D: port = &PORTD; break;
        default: return;
    }
    if (data_out == GPIO_HIGH) SET_BIT(*port, gpio_pin);
    else                       CLEAR_BIT(*port, gpio_pin);
}

void EXTI_init(EXTI_type_t type, EXTI_trigger_t trigger) {
    uint8_t shift = (type == EXTI_INT0) ? ISC00 : ISC10;

    CLEAR_BIT(EIMSK, type);                       // tắt ngắt khi cấu hình
    CLEAR_BIT(EICRA, shift);                      // xóa ISCn0
    CLEAR_BIT(EICRA, shift + 1);                  // xóa ISCn1
    SET_MASK(EICRA, (uint8_t)trigger << shift);   // ghi kiểu kích mới
    WRITE_VALUE(EIFR, 1U << type);                // ghi 1 để xóa cờ
    SET_BIT(EIMSK, type);                         // bật ngắt
}

void EXTI_enable(EXTI_type_t type) {SET_BIT(EIMSK, type);}

void EXTI_disable(EXTI_type_t type) {CLEAR_BIT(EIMSK, type);}