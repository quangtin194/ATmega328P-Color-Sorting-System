// #include "app/sorting_app.h"

// int main (void) {
//     // SETUP
//     App_init();
//     // SUPER LOOP
//     while (1) {
//         App_run();
//     }
    
//     return 0;
// }

#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    // PB5 output
    DDRB |= (1 << PB5);

    while (1)
    {
        PINB = (1 << PB5);
        _delay_ms(500);
    }

    return 0;
}