#ifndef __LCD_H__
#define __LCD_H__

// === Lib & defines ===
#include <stdint.h>

#define LCD_I2C_ADDRESS 0x27
#define LCD_CLEAR       0x01
#define LCD_INIT        0x30
#define LCD_INIT_4BIT   0x20
#define RS 0
#define RW 1
#define E  2
#define BL 3

// === Functions ====
void LCD_init(void);
void LCD_clear(void);
void LCD_set_cursor(uint8_t row, uint8_t col);
void LCD_print(const char *str);
void LCD_display_state(const char *state);
void LCD_display_prod(uint8_t total_prod, uint8_t red_prod, uint8_t green_prod, uint8_t another_prod);

#endif