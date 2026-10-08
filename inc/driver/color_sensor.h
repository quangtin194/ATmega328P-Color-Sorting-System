#ifndef __COLOR_SENSOR_H__
#define __COLOR_SENSOR_H__

// === Lib & defines ===
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "hal/i2c.h"

#define COLOR_SENSOR_I2C_ADDRESS 0x29  

// --- Register ---
#define COLOR_SENSOR_ENABLE  0x00
#define COLOR_SENSOR_ATIME   0x01
#define COLOR_SENSOR_CONTROL 0x0F
#define COLOR_SENSOR_ID      0x12
#define COLOR_SENSOR_STATUS  0x13
#define COLOR_SENSOR_RGBC    0x14      

// --- Command ---
#define COLOR_SENSOR_CMD_BYTE 0x80      // CMD=1, TYPE=00 : repeated (doc/ghi 1 reg)
#define COLOR_SENSOR_CMD_AUTO 0xA0      // CMD=1, TYPE=01 : auto-increment (doc nhieu reg lien tiep)

// --- Bit MASK ---
#define PON    0x01                     // ENABLE bit0
#define AEN    0x02                     // ENABLE bit1
#define AVALID 0x01                     // STATUS bit0

// --- Cau hinh ---
#define INTERGRATION_TIME 0xD5          // 103ms
#define X4_GAIN           0x01          // AGAIN = 01 -> 4x

#define CLEAR_MIN   100                 // Min of clear channel

// Classify
#define K1 3
#define K2 2                            // K1/K2

// === Variables ====
typedef enum {
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_UNKNOWN
} ColorSensor_color_t;

typedef enum {
    COLOR_SENSOR_OK,
    COLOR_SENSOR_ERROR
} ColorSensor_status_t;

// === User Functions ====
ColorSensor_status_t ColorSensor_check_id(void);
ColorSensor_status_t ColorSensor_init(void);
ColorSensor_status_t ColorSensor_enable(void);
ColorSensor_status_t ColorSensor_disable(void);

ColorSensor_status_t ColorSensor_read(uint16_t *clear, uint16_t *red, uint16_t *green, uint16_t *blue);

ColorSensor_status_t ColorSensor_calibrate_white(void);
ColorSensor_color_t ColorSensor_isColor(void);

#endif