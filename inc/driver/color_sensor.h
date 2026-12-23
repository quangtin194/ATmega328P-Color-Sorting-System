#ifndef __COLOR_SENSOR_H__
#define __COLOR_SENSOR_H__

// === Lib & defines ===
#include <stdint.h>

#define COLOR_SENSOR_I2C_ADDRESS 0x29

// --- Register ---
#define COLOR_SENSOR_ENABLE  0x00
#define COLOR_SENSOR_ATIME   0x01
#define COLOR_SENSOR_CONTROL 0x0F
#define COLOR_SENSOR_STATUS  0x13
#define COLOR_SENSOR_RGBC    0x14

// --- Command ---
#define COLOR_SENSOR_CMD_BYTE 0x80
#define COLOR_SENSOR_CMD_AUTO 0xA0

// --- Bit position ---
#define PON_BIT    0
#define AEN_BIT    1
#define AVALID_BIT 0

// --- Config ---
#define INTEGRATION_TIME 0xD5
#define X4_GAIN          0x01
#define CLEAR_MIN        100

// --- White balance (256 = 1.0) ---
#define GAIN_R 256
#define GAIN_G 256
#define GAIN_B 256

// --- Classify: ratio = NUM / DEN ---
#define COLOR_RATIO_NUM 3
#define COLOR_RATIO_DEN 2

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
ColorSensor_status_t ColorSensor_init(void);
ColorSensor_status_t ColorSensor_read(uint16_t *clear, uint16_t *red, uint16_t *green, uint16_t *blue);
ColorSensor_color_t ColorSensor_isColor(void);

#endif
