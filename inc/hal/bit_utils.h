#ifndef BIT_UTILS_H
#define BIT_UTILS_H

// === Defines ===
#define SET_BIT(reg, bit)       ((reg) |=  (1U << (bit)))
#define CLEAR_BIT(reg, bit)     ((reg) &= ~(1U << (bit)))
#define TOGGLE_BIT(reg, bit)    ((reg) ^=  (1U << (bit)))
#define READ_BIT(reg, bit)      (((reg) >> (bit)) & 1U)
#define WRITE_VALUE(reg, value) (((reg) = (value)))
#define READ_VALUE(buffer, reg) ((buffer) = (reg))
#define SET_MASK(reg, mask)     ((reg) |= (mask))
#define CLEAR_MASK(reg, mask)   ((reg) &= ~(mask))

#endif
