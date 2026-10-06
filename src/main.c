#include "config.h"

int main(void)
{
    LCD_init();
    LCD_clear();
    LCD_set_cursor(2, 8);
    LCD_print("Hello, World!");
    while (1)
    {
        for (uint8_t i = 0; i < 256; i++) {
            Motor_set_speed(i);
            // _delay_ms(10);

        }
        Motor_stop();
        _delay_ms(1000);
        Motor_start();
        
    }
}