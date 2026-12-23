#include "driver/color_sensor.h"
#include "hal/i2c.h"
#include "hal/bit_utils.h"
#include <util/delay.h>

// === Private Functions ===
static ColorSensor_status_t write_reg(uint8_t reg, uint8_t value) {
    uint8_t buf[2];
    buf[0] = reg;
    SET_MASK(buf[0], COLOR_SENSOR_CMD_BYTE);
    buf[1] = value;

    return I2C_write(COLOR_SENSOR_I2C_ADDRESS, buf, 2, I2C_TIMEOUT_US)
           ? COLOR_SENSOR_OK : COLOR_SENSOR_ERROR;
}

static ColorSensor_status_t wait_valid(void) {
    uint8_t cmd = COLOR_SENSOR_STATUS;
    uint8_t status;
    SET_MASK(cmd, COLOR_SENSOR_CMD_BYTE);

    for (uint8_t i = 0; i < 50; i++) {
        if (!I2C_write_read(COLOR_SENSOR_I2C_ADDRESS, &cmd, 1, &status, 1, I2C_TIMEOUT_US)) {
            return COLOR_SENSOR_ERROR;
        }
        if (READ_BIT(status, AVALID_BIT)) return COLOR_SENSOR_OK;
        _delay_ms(5);
    }

    return COLOR_SENSOR_ERROR;
}

static ColorSensor_color_t classify(uint32_t r, uint32_t g, uint32_t b) {
    if ((r * COLOR_RATIO_DEN > g * COLOR_RATIO_NUM) && (r * COLOR_RATIO_DEN > b * COLOR_RATIO_NUM)) {
        return COLOR_RED;
    }
    if ((g * COLOR_RATIO_DEN > r * COLOR_RATIO_NUM) && (g * COLOR_RATIO_DEN > b * COLOR_RATIO_NUM)) {
        return COLOR_GREEN;
    }
    if ((b * COLOR_RATIO_DEN > r * COLOR_RATIO_NUM) && (b * COLOR_RATIO_DEN > g * COLOR_RATIO_NUM)) {
        return COLOR_BLUE;
    }

    return COLOR_UNKNOWN;
}

// === User Functions ===
ColorSensor_status_t ColorSensor_init(void) {
    uint8_t enable = 0;
    SET_BIT(enable, PON_BIT);

    if (write_reg(COLOR_SENSOR_ENABLE, enable) != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    _delay_ms(3);

    if (write_reg(COLOR_SENSOR_ATIME, INTEGRATION_TIME) != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    if (write_reg(COLOR_SENSOR_CONTROL, X4_GAIN) != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    SET_BIT(enable, AEN_BIT);
    return write_reg(COLOR_SENSOR_ENABLE, enable);
}

ColorSensor_status_t ColorSensor_read(uint16_t *clear, uint16_t *red, uint16_t *green, uint16_t *blue) {
    uint8_t cmd = COLOR_SENSOR_RGBC;
    uint8_t d[8];
    SET_MASK(cmd, COLOR_SENSOR_CMD_AUTO);

    if (wait_valid() != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    if (!I2C_write_read(COLOR_SENSOR_I2C_ADDRESS, &cmd, 1, d, 8, I2C_TIMEOUT_US)) {
        return COLOR_SENSOR_ERROR;
    }

    *clear = (uint16_t)d[1] * 256 + d[0];
    *red   = (uint16_t)d[3] * 256 + d[2];
    *green = (uint16_t)d[5] * 256 + d[4];
    *blue  = (uint16_t)d[7] * 256 + d[6];

    return COLOR_SENSOR_OK;
}

ColorSensor_color_t ColorSensor_isColor(void) {
    uint16_t c, r, g, b;

    if (ColorSensor_read(&c, &r, &g, &b) != COLOR_SENSOR_OK) {
        return COLOR_UNKNOWN;
    }

    if (c < CLEAR_MIN) {
        return COLOR_UNKNOWN;
    }

    return classify((uint32_t)r * GAIN_R / 256,
                    (uint32_t)g * GAIN_G / 256,
                    (uint32_t)b * GAIN_B / 256);
}
