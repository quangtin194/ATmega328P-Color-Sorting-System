#include "hal/i2c.h"
#include "hal/bit_utils.h"
#include <avr/io.h>
#include <util/delay.h>

// === Private defines ===
#define I2C_POLL_US          10U     // Chu kỳ kiểm tra cờ

// === Private Functions ===
static void I2C_reset(void) {
    WRITE_VALUE(TWCR, 0x00);
    WRITE_VALUE(TWCR, (1 << TWEN));
}

static uint8_t I2C_wait(uint16_t timeout_us) {
    uint16_t n = timeout_us / I2C_POLL_US;

    while (!READ_BIT(TWCR, TWINT)) {
        if (n == 0) {
            I2C_reset();
            return 0;
        }
        n--;
        _delay_us(I2C_POLL_US);
    }

    return 1;
}

// Gửi 1 byte (SLA hoặc data) và kiểm tra trạng thái mong đợi
static uint8_t I2C_send(uint8_t byte, uint8_t expected_status, uint16_t timeout_us) {
    WRITE_VALUE(TWDR, byte);
    WRITE_VALUE(TWCR, (1 << TWINT) | (1 << TWEN));

    if (!I2C_wait(timeout_us)) {
        return 0;
    }

    return (TWSR & I2C_STATUS_MASK) == expected_status;
}

// === Functions ====
void I2C_init(void) {
    SET_BIT(PORTC, PC4);
    SET_BIT(PORTC, PC5);
    WRITE_VALUE(TWSR, 0x00);                 // Prescaler = 1
    WRITE_VALUE(TWBR, 72);                   // SCL = 100 kHz, F_CPU = 16 MHz
    WRITE_VALUE(TWCR, (1 << TWEN));
}

uint8_t I2C_start(uint16_t timeout_us) {
    WRITE_VALUE(TWCR, (1 << TWINT) | (1 << TWSTA) | (1 << TWEN));

    if (!I2C_wait(timeout_us)) {
        return 0;
    }

    uint8_t status = TWSR & I2C_STATUS_MASK;

    return (status == I2C_START) || (status == I2C_REPEATED_START);
}

uint8_t I2C_stop(uint16_t timeout_us) {
    WRITE_VALUE(TWCR, (1 << TWINT) | (1 << TWSTO) | (1 << TWEN));

    uint16_t n = timeout_us / I2C_POLL_US;

    while (READ_BIT(TWCR, TWSTO)) {
        if (n == 0) {
            I2C_reset();
            return 0;
        }
        n--;
        _delay_us(I2C_POLL_US);
    }

    return 1;
}

uint8_t I2C_receive(uint8_t *data, uint8_t length, uint16_t timeout_us) {
    if ((data == 0) || (length == 0)) {
        return 0;
    }

    for (uint8_t i = 0; i < length; i++) {
        uint8_t expected_status;

        if (i < (length - 1)) {              // Còn byte sau: trả ACK
            WRITE_VALUE(TWCR, (1 << TWINT) | (1 << TWEA) | (1 << TWEN));
            expected_status = I2C_MR_DATA_ACK;
        }
        else {                               // Byte cuối: trả NACK
            WRITE_VALUE(TWCR, (1 << TWINT) | (1 << TWEN));
            expected_status = I2C_MR_DATA_NACK;
        }

        if (!I2C_wait(timeout_us)) {
            return 0;
        }

        if ((TWSR & I2C_STATUS_MASK) != expected_status) {
            return 0;
        }

        data[i] = TWDR;
    }

    return 1;
}

uint8_t I2C_write(uint8_t address, const uint8_t *data, uint8_t length, uint16_t timeout_us) {
    if ((data == 0) && (length > 0)) {
        return 0;
    }

    if (!I2C_start(timeout_us) || !I2C_send((address << 1) | 0, I2C_MT_SLA_ACK, timeout_us)) {
        I2C_stop(timeout_us);
        return 0;
    }

    for (uint8_t i = 0; i < length; i++) {
        if (!I2C_send(data[i], I2C_MT_DATA_ACK, timeout_us)) {
            I2C_stop(timeout_us);
            return 0;
        }
    }

    if (!I2C_stop(timeout_us)) {
        return 0;
    }

    return 1;
}

uint8_t I2C_read(uint8_t address, uint8_t *data, uint8_t length, uint16_t timeout_us) {
    if ((data == 0) || (length == 0)) {
        return 0;
    }

    if (!I2C_start(timeout_us) ||
        !I2C_send((address << 1) | 1, I2C_MR_SLA_ACK, timeout_us) ||
        !I2C_receive(data, length, timeout_us)) {
        I2C_stop(timeout_us);
        return 0;
    }

    if (!I2C_stop(timeout_us)) {
        return 0;
    }

    return 1;
}

uint8_t I2C_write_read(
    uint8_t address,
    const uint8_t *write_data,
    uint8_t write_length,
    uint8_t *read_data,
    uint8_t read_length,
    uint16_t timeout_us
) {
    if ((write_data == 0) || (write_length == 0) ||
        (read_data == 0) || (read_length == 0)) {
        return 0;
    }

    // === START + SLA+W ===
    if (!I2C_start(timeout_us) || !I2C_send((address << 1) | 0, I2C_MT_SLA_ACK, timeout_us)) {
        I2C_stop(timeout_us);
        return 0;
    }

    // === Write data ===
    for (uint8_t i = 0; i < write_length; i++) {
        if (!I2C_send(write_data[i], I2C_MT_DATA_ACK, timeout_us)) {
            I2C_stop(timeout_us);
            return 0;
        }
    }

    // === Repeated START + SLA+R + Read data ===
    if (!I2C_start(timeout_us) ||
        !I2C_send((address << 1) | 1, I2C_MR_SLA_ACK, timeout_us) ||
        !I2C_receive(read_data, read_length, timeout_us)) {
        I2C_stop(timeout_us);
        return 0;
    }

    // === STOP ===
    if (!I2C_stop(timeout_us)) {
        return 0;
    }

    return 1;
}