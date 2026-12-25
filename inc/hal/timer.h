#ifndef _TIMER_H
#define _TIMER_H

// === Lib & defines ===
#include <stdint.h>

typedef enum {
    TIMER0, 
    TIMER1, 
    TIMER2
} Timer_type_t;

typedef enum {
    TIMER_CH_A, 
    TIMER_CH_B
} Timer_channel_t;

// === Functions ====
// void Timer_delay();
void Timer_PWM_init(Timer_type_t timer, uint16_t top_value);
void Timer_PWM_set_compare(Timer_type_t timer, Timer_channel_t ch, uint16_t value);
void Timer_start(Timer_type_t timer);
void Timer_stop(Timer_type_t timer);
void Timer_reset(Timer_type_t timer);
 
#endif