#ifndef I2C_H
#define I2C_H

#include <avr/io.h>
#include <stdint.h>

void I2C_init(void);

uint8_t I2C_start(void);
uint8_t I2C_stop(void);
uint8_t I2C_transmit(uint8_t data);
uint8_t I2C_receive(uint8_t *data, uint8_t length);

uint8_t I2C_write(uint8_t address, uint8_t *data, uint8_t length);
uint8_t I2C_read(uint8_t address, uint8_t *data, uint8_t length);

#endif