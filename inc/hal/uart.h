#ifndef UART_H
#define UART_H

// === Lib & defines ===
#include <stdint.h>

// === Functions ===
void UART_init(void);
void UART_transmit(const char *msg, uint8_t size_of_msg);
void UART_send_string(const char *str);
void UART_receive(char *buffer, uint8_t size);

#endif
