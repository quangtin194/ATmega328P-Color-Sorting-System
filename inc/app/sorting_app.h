#ifndef SORTING_APP_H
#define SORTING_APP_H

// === Lib & defines ===
#include "driver/button.h"
#include "driver/color_sensor.h"
#include "driver/ir_sensor.h"
#include "driver/lcd.h"
#include "driver/mortor.h"
#include "driver/servo.h"
#include <util/delay.h>
#include <avr/interrupt.h>

#define OPEN_ANGLE  90
#define CLOSE_ANGLE 0
#define TIMEOUT_AUTO_A  1000         // ms, servo 1 (green)
#define TIMEOUT_AUTO_B  2000         // ms, servo 2 (red)
#define IR_TO_COLOR_MS  250          // ms
#define MOTOR_SPEED     128          // duty cycle (%)
#define SERVO_RETURN_MS 500          // ms
#define MAX_COUNT       99

// === Variables ===
typedef enum {
    INIT_MODE,
    STOP_MODE,
    SELECT_MODE,
    AUTO_MODE,
    MANUAL_MODE,
    NONE
} App_state_t;

// === Functions ===
void App_init(void);
void App_run(void);

#endif
