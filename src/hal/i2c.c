#include "hal/i2c.h"

#define I2C_STATUS_MASK      0xF8    // Mask 5 bit trạng thái TW_STATUS

#define I2C_START            0x08    // START condition đã được truyền
#define I2C_REPEATED_START   0x10    // Repeated START condition đã được truyền

#define I2C_MT_SLA_ACK       0x18    // Master Transmitter: SLA+W đã nhận ACK
#define I2C_MT_SLA_NACK      0x20    // Master Transmitter: SLA+W đã nhận NACK
#define I2C_MT_DATA_ACK      0x28    // Master Transmitter: Data đã nhận ACK
#define I2C_MT_DATA_NACK     0x30    // Master Transmitter: Data đã nhận NACK

#define I2C_MR_SLA_ACK       0x40    // Master Receiver: SLA+R đã nhận ACK
#define I2C_MR_SLA_NACK      0x48    // Master Receiver: SLA+R đã nhận NACK
#define I2C_MR_DATA_ACK      0x50    // Master Receiver: Data đã nhận ACK
#define I2C_MR_DATA_NACK     0x58    // Master Receiver: Data đã nhận NACK

// === User functions ====

void I2C_init(void) {
    TWSR = 0x00;
    TWBR = 72;
    TWCR = (1 << TWEN);
}

uint8_t I2C_start(void) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);

    while (!(TWCR & (1 << TWINT)));

    uint8_t status = TWSR & I2C_STATUS_MASK;

    if ((status == I2C_START) || (status == I2C_REPEATED_START)) {
        return 1;
    }

    return 0;
}

uint8_t I2C_stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);

    while (TWCR & (1 << TWSTO));

    return 1;
}

uint8_t I2C_transmit(uint8_t data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);

    while (!(TWCR & (1 << TWINT)));

    uint8_t status = TWSR & I2C_STATUS_MASK;

    if ((status == I2C_MT_SLA_ACK) ||
        (status == I2C_MT_DATA_ACK)) {
        return 1;
    }

    return 0;
}

uint8_t I2C_receive(uint8_t *data, uint8_t length) {
    if ((data == 0) || (length == 0)) {
        return 0;
    }

    for (uint8_t i = 0; i < length; i++) {

        if (i < (length - 1)) {
            TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN);
        }
        else {
            TWCR = (1 << TWINT) | (1 << TWEN);
        }

        while (!(TWCR & (1 << TWINT)));

        uint8_t status = TWSR & I2C_STATUS_MASK;

        if (i < (length - 1)) {
            if (status != I2C_MR_DATA_ACK) {
                return 0;
            }
        }
        else {
            if (status != I2C_MR_DATA_NACK) {
                return 0;
            }
        }

        data[i] = TWDR;
    }

    return 1;
}

uint8_t I2C_write(uint8_t address, uint8_t *data, uint8_t length) {
    if ((data == 0) && (length > 0)) {
        return 0;
    }

    if (!I2C_start()) {
        return 0;
    }

    TWDR = (address << 1) | 0;
    TWCR = (1 << TWINT) | (1 << TWEN);

    while (!(TWCR & (1 << TWINT)));

    if ((TWSR & I2C_STATUS_MASK) != I2C_MT_SLA_ACK) {
        I2C_stop();
        return 0;
    }

    for (uint8_t i = 0; i < length; i++) {
        TWDR = data[i];
        TWCR = (1 << TWINT) | (1 << TWEN);

        while (!(TWCR & (1 << TWINT)));

        if ((TWSR & I2C_STATUS_MASK) != I2C_MT_DATA_ACK) {
            I2C_stop();
            return 0;
        }
    }

    I2C_stop();

    return 1;
}

uint8_t I2C_read(uint8_t address, uint8_t *data, uint8_t length) {
    if ((data == 0) || (length == 0)) {
        return 0;
    }

    if (!I2C_start()) {
        return 0;
    }

    TWDR = (address << 1) | 1;
    TWCR = (1 << TWINT) | (1 << TWEN);

    while (!(TWCR & (1 << TWINT)));

    if ((TWSR & I2C_STATUS_MASK) != I2C_MR_SLA_ACK) {
        I2C_stop();
        return 0;
    }

    if (!I2C_receive(data, length)) {
        I2C_stop();
        return 0;
    }

    I2C_stop();

    return 1;
}

uint8_t I2C_write_read(
    uint8_t address,
    uint8_t *write_data,
    uint8_t write_length,
    uint8_t *read_data,
    uint8_t read_length
) {
    if ((write_data == 0 && write_length > 0) ||
        (read_data == 0 && read_length > 0) ||
        (write_length == 0) ||
        (read_length == 0)) {
        return 0;
    }

    // === START ===
    if (!I2C_start()) {
        return 0;
    }

    // === SLA+W ===
    TWDR = (address << 1) | 0;
    TWCR = (1 << TWINT) | (1 << TWEN);

    while (!(TWCR & (1 << TWINT)));

    if ((TWSR & I2C_STATUS_MASK) != I2C_MT_SLA_ACK) {
        I2C_stop();
        return 0;
    }

    // === Write data ===
    for (uint8_t i = 0; i < write_length; i++) {
        TWDR = write_data[i];
        TWCR = (1 << TWINT) | (1 << TWEN);

        while (!(TWCR & (1 << TWINT)));

        if ((TWSR & I2C_STATUS_MASK) != I2C_MT_DATA_ACK) {
            I2C_stop();
            return 0;
        }
    }

    // === Repeated START ===
    if (!I2C_start()) {
        I2C_stop();
        return 0;
    }

    // === SLA+R ===
    TWDR = (address << 1) | 1;
    TWCR = (1 << TWINT) | (1 << TWEN);

    while (!(TWCR & (1 << TWINT)));

    if ((TWSR & I2C_STATUS_MASK) != I2C_MR_SLA_ACK) {
        I2C_stop();
        return 0;
    }

    // === Read data ===
    if (!I2C_receive(read_data, read_length)) {
        I2C_stop();
        return 0;
    }

    // === STOP ===
    I2C_stop();

    return 1;
}