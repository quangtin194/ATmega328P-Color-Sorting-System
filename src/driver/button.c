#include "driver/button.h"

// === ISR functions ====
ISR(INT0_vect) {
    
}

ISR(INT1_vect) {
    
}

// === User functions ====
void Button_Init(void) {
    DDRC &= 0;
    PORTC |= 0x03;
    DDRD &= 0;
    PORTD |= 0x0C;

    EIMSK |= (1 << INT0);
    EICRA = ISC10;        // falling edge triggers interrupt

    SREG |= (1 << SREG_I);
}

void Button_mode_enable(void) {
    EIMSK |= (1 << INT1);
}
void Button_mode_disable(void) {
    EIMSK &= ~(1 << INT1);
}
void Button_UorD(void) {

}

void Button_Blink(void) {
    PORTB |= (1 << PB5);
    _delay_ms(100);
    PORTB &= ~(1 << PB5);
    _delay_ms(100);
}