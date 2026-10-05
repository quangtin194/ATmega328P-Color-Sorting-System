#include <avr/io.h>
#include <util/delay.h>

#define LED PB5

int main(void)
{
    // PB5 (Arduino UNO D13) là output
    DDRB |= (1 << LED);

    while (1)
    {
        // LED ON
        PORTB |= (1 << LED);
        _delay_ms(200);

        // LED OFF
        PORTB &= ~(1 << LED);
        _delay_ms(200);
    }
}