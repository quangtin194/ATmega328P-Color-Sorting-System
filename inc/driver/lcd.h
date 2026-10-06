#ifndef __LCD_H__
#define __LCD_H__

// === Lib & defines ===
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "hal/i2c.h"

#define LCD_I2C_ADDRESS 0x27
#define LCD_CLEAR 0x01
#define LCD_INIT 0x30
#define LCD_INIT_4BIT 0x20
#define RS 0
#define RW 1
#define E 2

// === Functions ====
void LCD_init(void);
void LCD_clear(void);
void LCD_set_cursor(uint8_t row, uint8_t col);
void LCD_print(const char *str);


#endif