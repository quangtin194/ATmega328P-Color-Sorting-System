#ifndef __BUTTON_H__
#define __BUTTON_H__

// === Lib & defines ===
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <util/delay.h>

#define UP_BUTTON PC0
#define DOWN_BUTTON PC1
#define MODE_BUTTON PD2
#define ENTER_STOP_BUTTON PD3

// === Variables ====


// === Functions ====
void Button_init(void);
void Button_mode_enable(void);
void Button_mode_disable(void);
void Button_UorD(void);

void Button_Blink(void);

#endif