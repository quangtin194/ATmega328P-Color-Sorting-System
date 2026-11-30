#include "hal/uart.h"
#include "hal/bit_utils.h"
#include <avr/io.h>

#define UART_BAUD   38400UL
#define UART_UBRR   ((F_CPU + 8UL * UART_BAUD) / (16UL * UART_BAUD) - 1)   // X = 25

// === Private functions ===
static void UART_send_1byte(uint8_t byte) {
    while (!READ_BIT(UCSR0A, UDRE0));                       
    WRITE_VALUE(UDR0, byte);
}

static uint8_t UART_receive_1byte(void) {
    while (!READ_BIT(UCSR0A, RXC0));               
    return UDR0;
}

// === Functions ===
void UART_init(void) {
    WRITE_VALUE(UBRR0, UART_UBRR);
    WRITE_VALUE(UCSR0A, 0);                               
    WRITE_VALUE(UCSR0C, ((1 << UCSZ01) | (1 << UCSZ00)));  
    WRITE_VALUE(UCSR0B, ((1 << RXEN0) | (1 << TXEN0)));
}

void UART_transmit(const char *msg, uint8_t size_of_msg) {
    for (uint8_t i = 0; i < size_of_msg; i++) {
        UART_send_1byte(msg[i]);
    }
}

void UART_send_string(const char *str) {
    while (*str) {
        UART_send_1byte(*str++);
    }
}

void UART_receive(char *buffer, uint8_t size) {
    if (size == 0) return;

    uint8_t i = 0;
    while (i < (size - 1)) {
        char c = UART_receive_1byte();
        if (c == '\r') continue;
        if (c == '\n') break;
        buffer[i++] = c;
    }
    buffer[i] = '\0';
}
