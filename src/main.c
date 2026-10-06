#include "config.h"

int main(void)
{
    Motor_init();
    Motor_start();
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