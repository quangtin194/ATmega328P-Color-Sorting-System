#include "hal/timer.h"
#include "hal/bit_utils.h"
#include <avr/io.h>

// === Functions ====
void Timer_PWM_init(Timer_type_t timer, uint16_t top_value) {

    switch (timer) {
        case TIMER0:                                                       // PWM trên OC0B (PD5)
            CLEAR_BIT(PORTD, PD5);                                         // mức thấp khi timer dừng
            SET_BIT(DDRD, PD5);
            WRITE_VALUE(TCCR0A, ((1 << WGM00) | (1 << WGM01)));            // Timer0 mode FPWM7
            WRITE_VALUE(TCCR0B, (1 << WGM02));                             // chưa cấp clock
            WRITE_VALUE(OCR0A, (uint8_t)top_value);                        // TOP
            break;

        case TIMER1:                                                       // PWM trên OC1A (PB1), OC1B (PB2)
            CLEAR_BIT(PORTB, PB1);
            CLEAR_BIT(PORTB, PB2);
            SET_MASK(DDRB, ((1 << PB1) | (1 << PB2)));
            WRITE_VALUE(TCCR1A, (1 << WGM11));                             // Timer1 mode FPWM14
            WRITE_VALUE(TCCR1B, ((1 << WGM13) | (1 << WGM12)));            // chưa cấp clock
            WRITE_VALUE(ICR1, top_value);                                  // TOP
            break;

        default:                                                          
            return;
    }
}

void Timer_PWM_set_compare(Timer_type_t timer, Timer_channel_t ch, uint16_t value) {

    switch (timer) {
        case TIMER0:
            if (ch != TIMER_CH_B) return;                                  // OCR0A đang làm TOP
            WRITE_VALUE(OCR0B, (value > 0xFF) ? 0xFF : (uint8_t)value);
            break;

        case TIMER1:
            if (ch == TIMER_CH_A)      WRITE_VALUE(OCR1A, value);
            else if (ch == TIMER_CH_B) WRITE_VALUE(OCR1B, value);
            break;

        default:
            return;
    }
}

void Timer_start(Timer_type_t timer) {

    switch (timer) {
        case TIMER0:
            SET_BIT(TCCR0A, COM0B1);                                       // OC0B, non-inverting
            SET_MASK(TCCR0B, ((1 << CS00) | (1 << CS01)));                 // prescaler 64
            break;

        case TIMER1:
            SET_MASK(TCCR1A, ((1 << COM1A1) | (1 << COM1B1)));             // OC1A, OC1B
            SET_MASK(TCCR1B, ((1 << CS10) | (1 << CS11)));                 // prescaler 64
            break;

        default:
            return;
    }
}

void Timer_stop(Timer_type_t timer) {

    switch (timer) {
        case TIMER0:
            CLEAR_BIT(TCCR0A, COM0B1);                                     // ngắt chân
            CLEAR_BIT(TCCR0B, CS00);                                       // tắt clock
            CLEAR_BIT(TCCR0B, CS01);
            break;

        case TIMER1:
            CLEAR_BIT(TCCR1A, COM1A1);
            CLEAR_BIT(TCCR1A, COM1B1);
            CLEAR_BIT(TCCR1B, CS10);
            CLEAR_BIT(TCCR1B, CS11);
            break;

        default:
            return;
    }
}

void Timer_reset(Timer_type_t timer) {                                   

    switch (timer) {
        case TIMER0: WRITE_VALUE(TCNT0, 0); break;
        case TIMER1: WRITE_VALUE(TCNT1, 0); break;
        case TIMER2: WRITE_VALUE(TCNT2, 0); break;
        default: return;
    }
}
