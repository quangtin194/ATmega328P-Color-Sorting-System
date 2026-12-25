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

// --- Calibration (raw values) ---
#define BLACK_R 155
#define BLACK_G 243
#define BLACK_B 200

#define WHITE_R 1682
#define WHITE_G 2391
#define WHITE_B 2151

// --- Color range (0 - 255) ---
#define RED_R_MIN   59
#define GREEN_G_MIN 22
#define LOW_R_MAX   40
#define LOW_G_MAX   18
#define LOW_B_MAX   25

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
