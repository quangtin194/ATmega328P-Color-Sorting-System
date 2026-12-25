#include "app/sorting_app.h"

// === Lib & defines ===
#define MODE_isr  INT0_vect
#define ENTER_isr INT1_vect

// === Variables ===
static volatile App_state_t cur_state = INIT_MODE;
static volatile App_state_t pre_state = NONE;
static ColorSensor_color_t color = COLOR_UNKNOWN;
static Button_UD_t button_state = PRESS_NONE;
static volatile uint8_t is_update = 0;
static uint8_t is_open_1 = 0, is_open_2 = 0;        
static uint8_t total_count   = 0;
static uint8_t red_count     = 0;
static uint8_t green_count   = 0;
static uint8_t another_count = 0;

// === ISR callbacks ===
ISR(ENTER_isr) {
    if (cur_state == MANUAL_MODE && is_update) {
        is_update = 0;
    }
    else if (cur_state == AUTO_MODE || cur_state == MANUAL_MODE) {
        Motor_stop();
        cur_state = STOP_MODE;
        Button_mode_enable();
    }
}

ISR(MODE_isr) {
    if (cur_state == STOP_MODE && pre_state == STOP_MODE) {
        cur_state = SELECT_MODE;
        Button_mode_disable();
    }
}

// === Private functions ===
static void Servo_tray_1(void) {
    Servo_set_angle_A(OPEN_ANGLE);
    for (uint16_t t = 0; t < TIMEOUT_AUTO_A && cur_state == AUTO_MODE; t += 10) {
        _delay_ms(10);
    } 
    Servo_set_angle_A(CLOSE_ANGLE);
}

static void Servo_tray_2(void) {
    Servo_set_angle_B(OPEN_ANGLE);
    for (uint16_t t = 0; t < TIMEOUT_AUTO_B && cur_state == AUTO_MODE; t += 10) {
        _delay_ms(10);
    }
    Servo_set_angle_B(CLOSE_ANGLE);
}

// === Functions ===
void App_init(void) {                              
    Button_init();
    LCD_init();                                  
    ColorSensor_init();
    IR_sensor_init();
    Motor_init();
    Servo_init();

    Motor_set_speed(MOTOR_SPEED);
    Servo_set_angle_A(CLOSE_ANGLE);
    Servo_set_angle_B(CLOSE_ANGLE);
    Motor_start();
    Servo_start();

    cur_state = AUTO_MODE;
}

void App_run(void) {
    App_state_t state = cur_state;
    // Chay 1 lan khi co thay doi trang thai
    if (pre_state != state) {
        switch (state)
        {
        case STOP_MODE:
            Motor_stop();
            Servo_set_angle_A(CLOSE_ANGLE);
            Servo_set_angle_B(CLOSE_ANGLE);
            _delay_ms(SERVO_RETURN_MS);
            Servo_stop();
            LCD_display_state("STOP");
            LCD_display_prod(total_count, red_count, green_count, another_count);
            break;

        case SELECT_MODE:
            LCD_display_state("SELE");
            LCD_set_cursor(1, 0);
            LCD_print("UP:AUTO DN:MANU");
            break;

        case AUTO_MODE:
            LCD_display_state("AUTO");
            LCD_display_prod(total_count, red_count, green_count, another_count);
            break;

        case MANUAL_MODE:
            is_update = 0;
            is_open_1 = 0;
            is_open_2 = 0;
            LCD_display_state("MANU");
            LCD_display_prod(total_count, red_count, green_count, another_count);
            break;

        default: break;
        }
        pre_state = state;
    }

    // Chay lap khi o trang thai AUTO hoac MANUAL
    switch (state)
    {
    case SELECT_MODE: 
        button_state = Button_UorD();
        if (button_state == PRESS_UP)        cur_state = AUTO_MODE;
        else if (button_state == PRESS_DOWN) cur_state = MANUAL_MODE;
        else break;
        Motor_start();
        Servo_start();
        break;

    case AUTO_MODE:
        if (IR_sensor_detect() == 1) {
            _delay_ms(30);
            Motor_stop();
            for (uint16_t t = 0; t < IR_TO_COLOR_MS && cur_state == AUTO_MODE; t += 10) {
                _delay_ms(10);
            }
            if (cur_state != AUTO_MODE) break;
            
            // if (total_count < MAX_COUNT) total_count++;
            color = ColorSensor_isColor();
            if (cur_state != AUTO_MODE) break;
            Motor_start();
            if (color == COLOR_RED) {
                if (red_count < MAX_COUNT) red_count++;
                Servo_tray_2();
            }
            else if (color == COLOR_GREEN) {
                if (green_count < MAX_COUNT) green_count++;
                Servo_tray_1();
            }
            else if (another_count < MAX_COUNT) another_count++;
            if (total_count < MAX_COUNT) total_count++;
            LCD_display_prod(total_count, red_count, green_count, another_count);
            
            while (IR_sensor_detect() == 1 && cur_state == AUTO_MODE) {
                _delay_ms(10);
            }
        }
        
        break;

    case MANUAL_MODE:
        if (is_update == 0) {
            if (is_open_1) {
                Servo_set_angle_A(CLOSE_ANGLE); 
                is_open_1 = 0; 
            }
            if (is_open_2) {
                Servo_set_angle_B(CLOSE_ANGLE); 
                is_open_2 = 0; 
            }

            if (IR_sensor_detect() == 1) {
                _delay_ms(30);
                Motor_stop();
                for (uint16_t t = 0; t < IR_TO_COLOR_MS && cur_state == MANUAL_MODE; t += 10) {
                    _delay_ms(10);
                }
                if (cur_state != MANUAL_MODE) break;
                
                color = ColorSensor_isColor();
                if (cur_state != MANUAL_MODE) break;
                if (color == COLOR_RED) {
                    if (red_count < MAX_COUNT) red_count++;
                }
                else if (color == COLOR_GREEN) {
                    if (green_count < MAX_COUNT) green_count++;
                }
                else if (another_count < MAX_COUNT) another_count++;
                if (total_count < MAX_COUNT) total_count++;

                LCD_display_prod(total_count, red_count, green_count, another_count);
                is_update = 1;

                if (cur_state == MANUAL_MODE) Motor_start();

                while (IR_sensor_detect() == 1 && cur_state == MANUAL_MODE) {
                    _delay_ms(10);
                }  
            }
        }
        else {
            button_state = Button_UorD();
            if (button_state == PRESS_UP) {
                is_open_1 = !is_open_1;
                Servo_set_angle_A(is_open_1 ? OPEN_ANGLE : CLOSE_ANGLE);
            }
            else if (button_state == PRESS_DOWN) {
                is_open_2 = !is_open_2;
                Servo_set_angle_B(is_open_2 ? OPEN_ANGLE : CLOSE_ANGLE);
            }
        }
        break;

    default: break;
    }
}
