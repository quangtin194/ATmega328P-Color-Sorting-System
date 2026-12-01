#ifndef I2C_H
#define I2C_H

// === Lib & defines ===
#include <stdint.h>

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

#define I2C_TIMEOUT_US       1000U   // Timeout mặc định

// === Functions ====
void I2C_init(void);

uint8_t I2C_start(uint16_t timeout_us);
uint8_t I2C_stop(uint16_t timeout_us);
uint8_t I2C_receive(uint8_t *data, uint8_t length, uint16_t timeout_us);

uint8_t I2C_write(uint8_t address, const uint8_t *data, uint8_t length, uint16_t timeout_us);
uint8_t I2C_read(uint8_t address, uint8_t *data, uint8_t length, uint16_t timeout_us);
uint8_t I2C_write_read(
    uint8_t address,
    const uint8_t *write_data,
    uint8_t write_length,
    uint8_t *read_data,
    uint8_t read_length,
    uint16_t timeout_us
);

#endif