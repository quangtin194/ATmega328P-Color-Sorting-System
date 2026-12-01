#include "config.h"

int main (void) {
    // SETUP
    Button_init();
    ColorSensor_init();
    IR_sensor_init();
    LCD_init();
    Motor_init();
    Servo_init();

    // SUPER LOOP
    while (1)
    {
        /* code */
    }
    
    return 0;
}
