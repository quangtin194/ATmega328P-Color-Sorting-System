#include "driver/lcd.h"
#include "hal/i2c.h"
#include <util/delay.h>

// === User Functions ====

static void LCD_cmd_write_4bit(uint8_t cmd) {
    uint8_t i2c_data = (cmd & 0xF0) | (0 << RS) | (0 << RW) | (1 << E);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
    i2c_data &= ~(1 << E);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
}

static void LCD_data_write_4bit(uint8_t data) {
    uint8_t i2c_data = (data & 0xF0) | (1 << RS) | (0 << RW) | (1 << E);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
    i2c_data &= ~(1 << E);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
}

static void LCD_cmd_write_8bit(uint8_t cmd) {
    uint8_t temp = cmd;
    LCD_cmd_write_4bit(temp);
    temp <<= 4;
    LCD_cmd_write_4bit(temp);
}

static void LCD_data_write_8bit(uint8_t data) {
    uint8_t temp = data;
    LCD_data_write_4bit(temp);
    temp <<= 4;
    LCD_data_write_4bit(temp);
}

void LCD_init(void) {
    I2C_init();
    I2C_start(I2C_TIMEOUT_US);

    _delay_ms(25);
    LCD_cmd_write_4bit(LCD_INIT);
    _delay_ms(5);
    LCD_cmd_write_4bit(LCD_INIT);
    _delay_us(100);
    LCD_cmd_write_4bit(LCD_INIT);
    _delay_us(100);
    LCD_cmd_write_4bit(LCD_INIT_4BIT);
    _delay_us(100);

    LCD_cmd_write_8bit(0x28);      // Function set: 4-bit mode, 2 lines, 5x8 dots
    LCD_cmd_write_8bit(0x08);      // Display off
    LCD_cmd_write_8bit(LCD_CLEAR); // Clear display
    _delay_ms(2);
    LCD_cmd_write_8bit(0x06);      // Entry mode set: increment cursor, no shift
    LCD_cmd_write_8bit(0x0C);      // Display on, cursor off, blink off
}

void LCD_clear(void) {
    LCD_cmd_write_8bit(LCD_CLEAR);
    _delay_ms(2);
}

void LCD_set_cursor(uint8_t row, uint8_t col) {
    uint8_t address = (row == 0) ? 0x80 : 0xC0;
    address += col;
    LCD_cmd_write_8bit(address);
}

void LCD_print(const char *str) {
    while (*str) {
        LCD_data_write_8bit(*str++);
    }
}

void LCD_display_state(const char *state) {
    // TODO
}

void LCD_display_prod(uint8_t total_prod, uint8_t red_prod, uint8_t green_prod, uint8_t another_prod) {
    // TODO
}
