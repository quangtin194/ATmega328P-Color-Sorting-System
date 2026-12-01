#include "driver/color_sensor.h"

// === Private data ===
// He so can bang trang, dinh dang Q8 (256 = 1.0)
static uint32_t gain_r = 256;
static uint32_t gain_g = 256;
static uint32_t gain_b = 256;

#define GAIN_MAX 4096UL                 

// === Private Functions ===
static ColorSensor_status_t write_reg(uint8_t reg, uint8_t value) {
    uint8_t buf[2];
    buf[0] = COLOR_SENSOR_CMD_BYTE | reg;
    buf[1] = value;

    return I2C_write(COLOR_SENSOR_I2C_ADDRESS, buf, 2, I2C_TIMEOUT_US)
           ? COLOR_SENSOR_OK : COLOR_SENSOR_ERROR;
}

static ColorSensor_status_t read_reg(uint8_t reg, uint8_t *value) {
    uint8_t cmd = COLOR_SENSOR_CMD_BYTE | reg;

    return I2C_write_read(
               COLOR_SENSOR_I2C_ADDRESS, &cmd, 1, value, 1, I2C_TIMEOUT_US)
           ? COLOR_SENSOR_OK : COLOR_SENSOR_ERROR;
}

static ColorSensor_status_t wait_valid(void) {
    uint8_t status;

    for (uint8_t i = 0; i < 50; i++) {          // ~250 ms
        if (read_reg(COLOR_SENSOR_STATUS, &status) != COLOR_SENSOR_OK) {
            return COLOR_SENSOR_ERROR;
        }
        if (status & AVALID) return COLOR_SENSOR_OK;
        _delay_ms(5);
    }

    return COLOR_SENSOR_ERROR;                  // timeout
}

static uint32_t clamp_gain(uint32_t g) {
    return (g > GAIN_MAX) ? GAIN_MAX : g;
}

static ColorSensor_color_t classify(uint32_t r, uint32_t g, uint32_t b) {
    if ((r * K2 > g * K1) && (r * K2 > b * K1)) {
        return COLOR_RED;
    }
    if ((g * K2 > r * K1) && (g * K2 > b * K1)) {
        return COLOR_GREEN;
    }
    if ((b * K2 > r * K1) && (b * K2 > g * K1)) {
        return COLOR_BLUE;
    }

    return COLOR_UNKNOWN;
}

// === User Functions ===
ColorSensor_status_t ColorSensor_check_id(void) {
    uint8_t id;

    if (read_reg(COLOR_SENSOR_ID, &id) != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    // 0x44 -> TCS34721/TCS34725, 0x4D -> TCS34723/TCS34727
    return ((id == 0x44) || (id == 0x4D)) ? COLOR_SENSOR_OK : COLOR_SENSOR_ERROR;
}

ColorSensor_status_t ColorSensor_init(void) {
    I2C_init();

    // Power ON (PON = 0x01)
    if (write_reg(COLOR_SENSOR_ENABLE, PON) != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    // toi thieu 2.4 ms sau PON truoc khi bat RGBC
    _delay_ms(3);

    if (write_reg(COLOR_SENSOR_ATIME, INTERGRATION_TIME) != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    if (write_reg(COLOR_SENSOR_CONTROL, X4_GAIN) != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    // Bat RGBC: PON | AEN = 0x03
    return write_reg(COLOR_SENSOR_ENABLE, (uint8_t)(PON | AEN));
}

ColorSensor_status_t ColorSensor_enable(void) {
    return write_reg(COLOR_SENSOR_ENABLE, (uint8_t)(PON | AEN));
}

ColorSensor_status_t ColorSensor_disable(void) {
    return write_reg(COLOR_SENSOR_ENABLE, 0x00);
}

ColorSensor_status_t ColorSensor_read(uint16_t *clear, uint16_t *red, uint16_t *green, uint16_t *blue) {
    uint8_t cmd = COLOR_SENSOR_CMD_AUTO | COLOR_SENSOR_RGBC;   // 0xB4
    uint8_t d[8];

    if ((clear == 0) || (red == 0) || (green == 0) || (blue == 0)) {
        return COLOR_SENSOR_ERROR;
    }

    if (wait_valid() != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    if (!I2C_write_read(
            COLOR_SENSOR_I2C_ADDRESS, &cmd, 1, d, 8, I2C_TIMEOUT_US)) {
        return COLOR_SENSOR_ERROR;
    }

    // Thu tu register: CDATAL(0x14) CDATAH RDATAL RDATAH GDATAL GDATAH BDATAL BDATAH(0x1B)
    *clear = ((uint16_t)d[1] << 8) | d[0];
    *red   = ((uint16_t)d[3] << 8) | d[2];
    *green = ((uint16_t)d[5] << 8) | d[4];
    *blue  = ((uint16_t)d[7] << 8) | d[6];

    return COLOR_SENSOR_OK;
}

ColorSensor_status_t ColorSensor_calibrate_white(void) {
    uint16_t c, r, g, b;
    uint32_t m;

    if (ColorSensor_read(&c, &r, &g, &b) != COLOR_SENSOR_OK) {
        return COLOR_SENSOR_ERROR;
    }

    // Vat trang phai du sang va khong channel nao bang 0
    if ((c < CLEAR_MIN) || (r == 0) || (g == 0) || (b == 0)) {
        return COLOR_SENSOR_ERROR;
    }

    // Chuan hoa theo kenh lon nhat: sau khi bu, 3 kenh cua vat trang xap xi bang nhau
    m = r;
    if (g > m) m = g;
    if (b > m) m = b;

    gain_r = clamp_gain((m << 8) / r);
    gain_g = clamp_gain((m << 8) / g);
    gain_b = clamp_gain((m << 8) / b);

    return COLOR_SENSOR_OK;
}

ColorSensor_color_t ColorSensor_isColor(void) {
    uint16_t c, r, g, b;

    if (ColorSensor_read(&c, &r, &g, &b) != COLOR_SENSOR_OK) {
        return COLOR_UNKNOWN;
    }

    if (c < CLEAR_MIN) {
        return COLOR_UNKNOWN;           // qua toi hoạc khong co vat
    }

    uint32_t rn = ((uint32_t)r * gain_r) >> 8;
    uint32_t gn = ((uint32_t)g * gain_g) >> 8;
    uint32_t bn = ((uint32_t)b * gain_b) >> 8;

    return classify(rn, gn, bn);
}