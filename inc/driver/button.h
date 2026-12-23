#ifndef __BUTTON_H__
#define __BUTTON_H__

// === Lib & defines ===
#include <avr/io.h>

#define UP_BUTTON         PC0
#define DOWN_BUTTON       PC1
#define MODE_BUTTON       PD2
#define ENTER_STOP_BUTTON PD3

typedef enum {PRESS_UP, PRESS_DOWN, PRESS_NONE} Button_UD_t;

// === Variables ====


// === Functions ====
void Button_init(void);
void Button_mode_enable(void);
void Button_mode_disable(void);
Button_UD_t Button_UorD(void);   // polling 2 nút Up/Down

#endif