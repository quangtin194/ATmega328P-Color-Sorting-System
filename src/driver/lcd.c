#include "driver/lcd.h"
#include "hal/i2c.h"
#include "hal/bit_utils.h"
#include <util/delay.h>

// === User Functions ====

static void LCD_cmd_write_4bit(uint8_t cmd) {
    uint8_t i2c_data = cmd;
    CLEAR_MASK(i2c_data, 0x0F);
    SET_BIT(i2c_data, BL);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
    SET_BIT(i2c_data, E);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
    CLEAR_BIT(i2c_data, E);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
}

static void LCD_data_write_4bit(uint8_t data) {
    uint8_t i2c_data = data;
    CLEAR_MASK(i2c_data, 0x0F);
    SET_BIT(i2c_data, RS);
    SET_BIT(i2c_data, BL);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
    SET_BIT(i2c_data, E);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
    CLEAR_BIT(i2c_data, E);
    I2C_write(LCD_I2C_ADDRESS, &i2c_data, 1, I2C_TIMEOUT_US);
}

static void LCD_cmd_write_8bit(uint8_t cmd) {
    uint8_t temp = cmd;
    LCD_cmd_write_4bit(temp);
    temp *= 16;
    LCD_cmd_write_4bit(temp);
}

static void LCD_data_write_8bit(uint8_t data) {
    uint8_t temp = data;
    LCD_data_write_4bit(temp);
    temp *= 16;
    LCD_data_write_4bit(temp);
}

void LCD_init(void) {
    I2C_init();

    _delay_ms(50);
    LCD_cmd_write_4bit(LCD_INIT);
    _delay_ms(5);
    LCD_cmd_write_4bit(LCD_INIT);
    _delay_us(100);
    LCD_cmd_write_4bit(LCD_INIT);
    _delay_us(100);
    LCD_cmd_write_4bit(LCD_INIT_4BIT);
    _delay_us(100);

    LCD_cmd_write_8bit(0x28);
    LCD_cmd_write_8bit(0x08);
    LCD_cmd_write_8bit(LCD_CLEAR);
    _delay_ms(2);
    LCD_cmd_write_8bit(0x06);
    LCD_cmd_write_8bit(0x0C);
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
    LCD_clear();
    LCD_set_cursor(0, 0);
    LCD_print(state);
}

void LCD_display_prod(uint8_t total_prod, uint8_t red_prod, uint8_t green_prod, uint8_t another_prod) {
    char total[] = "T:00";
    char count[] = "R:00 G:00 A:00";

    total[2]  = '0' + total_prod / 10 % 10;
    total[3]  = '0' + total_prod % 10;
    count[2]  = '0' + red_prod / 10 % 10;
    count[3]  = '0' + red_prod % 10;
    count[7]  = '0' + green_prod / 10 % 10;
    count[8]  = '0' + green_prod % 10;
    count[12] = '0' + another_prod / 10 % 10;
    count[13] = '0' + another_prod % 10;

    LCD_set_cursor(0, 10);
    LCD_print(total);
    LCD_set_cursor(1, 0);
    LCD_print(count);
}
